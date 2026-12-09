#include "texture_loader.hpp"

#include <iostream>

#include "bmp_image.hpp"

namespace solar {

GLuint loadBmpTexture(const std::filesystem::path& filePath) {
    const BmpLoadResult loaded = loadBmpFromFile(filePath);
    if (!loaded.ok) {
        std::cerr << "[TextureLoader] " << loaded.error << '\n';
        return 0;
    }

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB,
        static_cast<GLsizei>(loaded.image.width),
        static_cast<GLsizei>(loaded.image.height),
        0,
        GL_BGR,
        GL_UNSIGNED_BYTE,
        loaded.image.bgrPixels.data()
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    return textureId;
}

} // namespace solar
