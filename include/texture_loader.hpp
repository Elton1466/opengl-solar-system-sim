#ifndef SOLAR_SYSTEM_TEXTURE_LOADER_HPP
#define SOLAR_SYSTEM_TEXTURE_LOADER_HPP

#include <GL/glut.h>

#include <filesystem>

namespace solar {

/**
 * Load a validated 24-bit BMP image from disk and upload it as an OpenGL 2D texture.
 * Returns 0 on failure (logging diagnostic details to stderr).
 */
GLuint loadBmpTexture(const std::filesystem::path& filePath);

} // namespace solar

#endif // SOLAR_SYSTEM_TEXTURE_LOADER_HPP
