#include "texture_loader.hpp"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

namespace {
uint32_t readLeUint32(const unsigned char* bytes) {
    uint32_t value = 0;
    std::memcpy(&value, bytes, sizeof(uint32_t));
    return value;
}
} // namespace

GLuint loadBmpTexture(const char* filePath) {
    unsigned char header[54];

    FILE* file = std::fopen(filePath, "rb");
    if (!file) {
        std::cerr << "[TextureLoader] File not found: " << filePath << '\n';
        return 0;
    }

    if (std::fread(header, 1, sizeof(header), file) != sizeof(header) ||
        header[0] != 'B' || header[1] != 'M') {
        std::cerr << "[TextureLoader] Invalid BMP file: " << filePath << '\n';
        std::fclose(file);
        return 0;
    }

    uint32_t dataOffset = readLeUint32(&header[0x0A]);
    uint32_t width = readLeUint32(&header[0x12]);
    uint32_t height = readLeUint32(&header[0x16]);
    uint32_t imageSize = readLeUint32(&header[0x22]);

    if (dataOffset == 0) {
        dataOffset = 54;
    }
    if (imageSize == 0) {
        imageSize = width * height * 3;
    }

    std::vector<unsigned char> pixels(imageSize);
    if (std::fseek(file, static_cast<long>(dataOffset), SEEK_SET) != 0 ||
        std::fread(pixels.data(), 1, imageSize, file) != imageSize) {
        std::cerr << "[TextureLoader] Failed reading pixel data: " << filePath << '\n';
        std::fclose(file);
        return 0;
    }
    std::fclose(file);

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB,
        static_cast<GLsizei>(width),
        static_cast<GLsizei>(height),
        0,
        GL_BGR,
        GL_UNSIGNED_BYTE,
        pixels.data()
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    return textureId;
}
