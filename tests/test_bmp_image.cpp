#include "bmp_image.hpp"
#include "simulation.hpp"

#include <array>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace {

void writeLeU16(std::vector<std::uint8_t>& buf, std::size_t offset, std::uint16_t val) {
    buf[offset] = static_cast<std::uint8_t>(val & 0xFFU);
    buf[offset + 1] = static_cast<std::uint8_t>((val >> 8U) & 0xFFU);
}

void writeLeU32(std::vector<std::uint8_t>& buf, std::size_t offset, std::uint32_t val) {
    buf[offset] = static_cast<std::uint8_t>(val & 0xFFU);
    buf[offset + 1] = static_cast<std::uint8_t>((val >> 8U) & 0xFFU);
    buf[offset + 2] = static_cast<std::uint8_t>((val >> 16U) & 0xFFU);
    buf[offset + 3] = static_cast<std::uint8_t>((val >> 24U) & 0xFFU);
}

std::vector<std::uint8_t> buildValidBmpBytes(std::int32_t width, std::int32_t height, std::uint16_t bpp = 24, std::uint32_t compression = 0) {
    const std::uint32_t absH = static_cast<std::uint32_t>(height < 0 ? -height : height);
    const std::uint32_t rowBytes = static_cast<std::uint32_t>(width) * 3U;
    const std::uint32_t paddedStride = (rowBytes + 3U) & ~3U;
    const std::uint32_t pixelBytes = paddedStride * absH;

    std::vector<std::uint8_t> buf(54U + pixelBytes, 0U);
    buf[0] = 'B';
    buf[1] = 'M';
    writeLeU32(buf, 0x02, static_cast<std::uint32_t>(buf.size()));
    writeLeU32(buf, 0x0A, 54U);
    writeLeU32(buf, 0x0E, 40U);
    writeLeU32(buf, 0x12, static_cast<std::uint32_t>(width));
    writeLeU32(buf, 0x16, static_cast<std::uint32_t>(height));
    writeLeU16(buf, 0x1A, 1U);
    writeLeU16(buf, 0x1C, bpp);
    writeLeU32(buf, 0x1E, compression);
    writeLeU32(buf, 0x22, pixelBytes);

    for (std::uint32_t r = 0; r < absH; ++r) {
        for (std::uint32_t c = 0; c < rowBytes; ++c) {
            buf[54U + r * paddedStride + c] = static_cast<std::uint8_t>((r * 31U + c) & 0xFFU);
        }
    }
    return buf;
}

void writeFile(const std::filesystem::path& path, const std::vector<std::uint8_t>& bytes) {
    std::ofstream out(path, std::ios::binary);
    assert(out.good());
    out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
}

void testAllBundledTexturesLoadCleanly() {
    const auto paths = solar::SolarSystemSimulation::allTexturePaths();
    assert(paths.size() == 11U);
    for (const auto& rel : paths) {
        const auto resolved = solar::resolveAssetPath(rel);
        const auto res = solar::loadBmpFromFile(resolved);
        assert(res.ok);
        assert(res.image.width > 0U);
        assert(res.image.height > 0U);
        assert(res.image.bgrPixels.size() ==
               static_cast<std::size_t>(res.image.width) * res.image.height * 3U);
    }
}

void testNonMultipleOfFourWidthStripsPaddingAndSupportsTopDown() {
    const auto tmpDir = std::filesystem::temp_directory_path();
    const auto paddedPath = tmpDir / "solar_test_padded_3x2.bmp";
    // Width=3 -> rowBytes=9, paddedStride=12 (3 bytes padding per scanline).
    auto bytes = buildValidBmpBytes(3, 2);
    writeFile(paddedPath, bytes);

    const auto res = solar::loadBmpFromFile(paddedPath);
    assert(res.ok);
    assert(res.image.width == 3U);
    assert(res.image.height == 2U);
    assert(res.image.bgrPixels.size() == 18U);
    // Row 0 byte 0 = 0, Row 1 byte 0 = 31 (padding bytes stripped).
    assert(res.image.bgrPixels[0] == 0U);
    assert(res.image.bgrPixels[9] == 31U);
    std::filesystem::remove(paddedPath);

    // Top-down BMP (negative height = -2) flips row 0 into bottom row 1.
    const auto topDownPath = tmpDir / "solar_test_topdown_3x2.bmp";
    auto tdBytes = buildValidBmpBytes(3, -2);
    writeFile(topDownPath, tdBytes);
    const auto tdRes = solar::loadBmpFromFile(topDownPath);
    assert(tdRes.ok);
    assert(tdRes.image.bgrPixels[0] == 31U);
    assert(tdRes.image.bgrPixels[9] == 0U);
    std::filesystem::remove(topDownPath);
}

void testRejectsMalformedAndSecurityEdgeCaseBmps() {
    const auto tmpDir = std::filesystem::temp_directory_path();
    const auto badPath = tmpDir / "solar_test_malformed.bmp";

    // 1. Regression CWE-125: header declares imageSize=16 for a 32x32 image.
    auto smallImgSize = buildValidBmpBytes(32, 32);
    writeLeU32(smallImgSize, 0x22, 16U);
    writeFile(badPath, smallImgSize);
    assert(!solar::loadBmpFromFile(badPath).ok);

    // 2. Regression CWE-190 / CWE-770: absurd dimensions (65536x65536) rejected before alloc.
    auto hugeDims = buildValidBmpBytes(4, 4);
    writeLeU32(hugeDims, 0x12, 65536U);
    writeLeU32(hugeDims, 0x16, 65536U);
    writeFile(badPath, hugeDims);
    assert(!solar::loadBmpFromFile(badPath).ok);

    // 3. Unsupported bit depth (32-bit BGRA).
    auto bpp32 = buildValidBmpBytes(4, 4, 32, 0);
    writeFile(badPath, bpp32);
    assert(!solar::loadBmpFromFile(badPath).ok);

    // 4. Compressed BMP (BI_RLE8 = 1).
    auto compressed = buildValidBmpBytes(4, 4, 24, 1);
    writeFile(badPath, compressed);
    assert(!solar::loadBmpFromFile(badPath).ok);

    // 5. Missing file.
    assert(!solar::loadBmpFromFile(tmpDir / "does_not_exist_999.bmp").ok);

    std::filesystem::remove(badPath);
}

} // namespace

int main() {
    testAllBundledTexturesLoadCleanly();
    testNonMultipleOfFourWidthStripsPaddingAndSupportsTopDown();
    testRejectsMalformedAndSecurityEdgeCaseBmps();
    std::cout << "[PASS] test_bmp_image\n";
    return 0;
}
