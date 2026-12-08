#ifndef SOLAR_SYSTEM_PLANET_HPP
#define SOLAR_SYSTEM_PLANET_HPP

#include <GL/glut.h>

struct PlanetInfo {
    const char* name;
    const char* diameter;
    const char* avgTemperature;
    const char* orbitalPeriod;
};

struct PlanetConfig {
    PlanetInfo info;
    const char* texturePath;
    float radius;
    float orbitRadius;
    float orbitSpeed;
    float rotationSpeed;
    bool hasMoon;
    bool hasRings;
};

struct PlanetState {
    float orbitAngle;
    float rotationAngle;
    GLuint textureId;
};

#endif // SOLAR_SYSTEM_PLANET_HPP
