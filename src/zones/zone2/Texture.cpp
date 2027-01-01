#include "zones/zone2/Texture.h"
#include "core/GL.h"
#include <cstdio>
#include <vector>

namespace zone2 {
unsigned int loadTexture(const char* path) {
    FILE* file = std::fopen(path, "rb");
    if (!file) {
        std::printf("Cannot open %s\n", path);
        return 0;
    }

    unsigned char header[54];
    std::fread(header, 1, 54, file);
    int width = *reinterpret_cast<int*>(&header[18]);
    int height = *reinterpret_cast<int*>(&header[22]);

    std::vector<unsigned char> pixels(width * height * 3);
    std::fread(pixels.data(), 1, pixels.size(), file);
    std::fclose(file);

    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, width, height, GL_BGR_EXT, GL_UNSIGNED_BYTE, pixels.data());
    return id;
}
}
