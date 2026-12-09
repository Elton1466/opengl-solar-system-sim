#include "bmp_image.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <limits>
#include <vector>

namespace solar {

namespace {

constexpr std::size_t kBmpHeaderSize = 54U;
constexpr std::uint32_t kMinDibHeaderSize = 40U;
constexpr std::uint16_t kSupportedBpp = 24U;
constexpr std::uint32_t kBiRgbCompression = 0U;

std::uint16_t readLeU16(const std::uint8_t* bytes) {
    return static_cast<std::uint16_t>(
        static_cast<std::uint16_t>(bytes[0]) |
        (static_cast<std::uint16_t>(bytes[1]) << 8U)
    );
}

std::uint32_t readLeU32(const std::uint8_t* bytes) {
    return static_cast<std::uint32_t>(bytes[0]) |
           (static_cast<std::uint32_t>(bytes[1]) << 8U) |
           (static_cast<std::uint32_t>(bytes[2]) << 16U) |
           (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

std::int32_t readLeI32(const std::uint8_t* bytes) {
    return static_cast<std::int32_t>(readLeU32(bytes));
}

BmpLoadResult fail(const std::string& message) {
    BmpLoadResult result;
    result.ok = false;
    result.error = message;
    return result;
}

} // namespace

BmpLoadResult loadBmpFromFile(const std::filesystem::path& filePath) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(filePath, ec) || ec) {
        return fail("BMP file not found: " + filePath.string());
    }

    const std::uintmax_t fileSize = std::filesystem::file_size(filePath, ec);
    if (ec || fileSize < kBmpHeaderSize) {
        return fail("BMP file is unreadable or truncated: " + filePath.string());
    }

    std::ifstream stream(filePath, std::ios::binary);
    if (!stream) {
        return fail("Failed to open BMP file: " + filePath.string());
    }

    std::array<std::uint8_t, kBmpHeaderSize> header{};
    stream.read(reinterpret_cast<char*>(header.data()), static_cast<std::streamsize>(header.size()));
    if (!stream || stream.gcount() != static_cast<std::streamsize>(header.size())) {
        return fail("Failed to read 54-byte BMP header: " + filePath.string());
    }

    if (header[0] != static_cast<std::uint8_t>('B') || header[1] != static_cast<std::uint8_t>('M')) {
        return fail("Invalid BMP signature (expected 'BM'): " + filePath.string());
    }

    const std::uint32_t dataOffset = readLeU32(&header[0x0A]);
    const std::uint32_t dibSize = readLeU32(&header[0x0E]);
    const std::int32_t rawWidth = readLeI32(&header[0x12]);
    const std::int32_t rawHeight = readLeI32(&header[0x16]);
    const std::uint16_t planes = readLeU16(&header[0x1A]);
    const std::uint16_t bitsPerPixel = readLeU16(&header[0x1C]);
    const std::uint32_t compression = readLeU32(&header[0x1E]);
    const std::uint32_t headerImageSize = readLeU32(&header[0x22]);

    if (dibSize < kMinDibHeaderSize) {
        return fail("Unsupported BMP DIB header size.");
    }
    if (planes != 1U) {
        return fail("Unsupported BMP color plane count (expected 1).");
    }
    if (bitsPerPixel != kSupportedBpp) {
        return fail("Unsupported BMP bit depth (expected 24-bit BGR).");
    }
    if (compression != kBiRgbCompression) {
        return fail("Compressed BMP files are not supported (expected BI_RGB).");
    }
    if (rawWidth <= 0 || rawHeight == 0 || rawHeight == std::numeric_limits<std::int32_t>::min()) {
        return fail("Invalid BMP dimensions.");
    }

    const bool topDown = rawHeight < 0;
    const std::uint32_t width = static_cast<std::uint32_t>(rawWidth);
    const std::uint32_t height = static_cast<std::uint32_t>(topDown ? -rawHeight : rawHeight);

    if (width > kMaxBmpDimension || height > kMaxBmpDimension) {
        return fail("BMP dimensions exceed safety limit (8192x8192).");
    }
    if (dataOffset < kBmpHeaderSize) {
        return fail("Invalid BMP pixel data offset (< 54).");
    }

    const std::uint64_t rowBytes = static_cast<std::uint64_t>(width) * 3ULL;
    const std::uint64_t paddedRowStride = (rowBytes + 3ULL) & ~3ULL;
    const std::uint64_t requiredPixelBytes = paddedRowStride * static_cast<std::uint64_t>(height);
    const std::uint64_t packedPixelBytes = rowBytes * static_cast<std::uint64_t>(height);

    if (headerImageSize != 0U && static_cast<std::uint64_t>(headerImageSize) < requiredPixelBytes) {
        return fail("BMP header imageSize is smaller than required pixel payload.");
    }
    if (static_cast<std::uint64_t>(dataOffset) > fileSize ||
        requiredPixelBytes > static_cast<std::uint64_t>(fileSize) - static_cast<std::uint64_t>(dataOffset)) {
        return fail("BMP file truncated before expected pixel payload end.");
    }

    stream.seekg(static_cast<std::streamoff>(dataOffset), std::ios::beg);
    if (!stream) {
        return fail("Failed seeking to BMP pixel payload.");
    }

    BmpLoadResult result;
    result.image.width = width;
    result.image.height = height;
    result.image.bgrPixels.resize(static_cast<std::size_t>(packedPixelBytes));

    std::vector<std::uint8_t> scanline(static_cast<std::size_t>(paddedRowStride));
    for (std::uint32_t row = 0; row < height; ++row) {
        stream.read(
            reinterpret_cast<char*>(scanline.data()),
            static_cast<std::streamsize>(paddedRowStride)
        );
        if (!stream || stream.gcount() != static_cast<std::streamsize>(paddedRowStride)) {
            return fail("Unexpected EOF while reading BMP scanlines.");
        }

        const std::uint32_t targetRow = topDown ? (height - 1U - row) : row;
        const std::size_t dstOffset = static_cast<std::size_t>(targetRow) * static_cast<std::size_t>(rowBytes);
        std::copy_n(scanline.begin(), static_cast<std::size_t>(rowBytes), result.image.bgrPixels.begin() + static_cast<std::ptrdiff_t>(dstOffset));
    }

    result.ok = true;
    return result;
}

std::filesystem::path resolveAssetPath(
    const std::filesystem::path& relativePath,
    const std::filesystem::path& executablePath
) {
    std::error_code ec;
    if (relativePath.is_absolute() && std::filesystem::exists(relativePath, ec)) {
        return relativePath;
    }

    std::vector<std::filesystem::path> candidates;
    candidates.push_back(relativePath);
    candidates.push_back(std::filesystem::path("..") / relativePath);

    if (!executablePath.empty()) {
        std::filesystem::path execDir = std::filesystem::weakly_canonical(executablePath, ec).parent_path();
        if (!ec && !execDir.empty()) {
            candidates.push_back(execDir / relativePath);
            candidates.push_back(execDir / ".." / relativePath);
        }
    }

    for (const auto& candidate : candidates) {
        if (std::filesystem::is_regular_file(candidate, ec) && !ec) {
            return candidate;
        }
    }

    return relativePath;
}

} // namespace solar
