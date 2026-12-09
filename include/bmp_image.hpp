#ifndef SOLAR_SYSTEM_BMP_IMAGE_HPP
#define SOLAR_SYSTEM_BMP_IMAGE_HPP

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace solar {

constexpr std::uint32_t kMaxBmpDimension = 8192U;

struct BmpImage {
    std::uint32_t width{0};
    std::uint32_t height{0};
    // Tightly packed 24-bit BGR pixels (bottom-up order, width * height * 3 bytes).
    std::vector<std::uint8_t> bgrPixels;
};

struct BmpLoadResult {
    bool ok{false};
    BmpImage image{};
    std::string error{};
};

/**
 * Parse a 24-bit uncompressed BMP file safely using RAII file I/O.
 * Validates header fields, prevents 32-bit overflow and oversized allocations,
 * supports top-down (negative height) BMPs, and strips 4-byte scanline padding.
 */
BmpLoadResult loadBmpFromFile(const std::filesystem::path& filePath);

/**
 * Resolve an asset path from CWD, parent directory (e.g. when launched from build/),
 * or relative to the executable directory.
 */
std::filesystem::path resolveAssetPath(
    const std::filesystem::path& relativePath,
    const std::filesystem::path& executablePath = {}
);

} // namespace solar

#endif // SOLAR_SYSTEM_BMP_IMAGE_HPP
