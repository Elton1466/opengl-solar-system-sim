#ifndef SOLAR_SYSTEM_PLANET_HPP
#define SOLAR_SYSTEM_PLANET_HPP

#include <array>

namespace solar {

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
    float orbitSpeedDegPerSec;
    float rotationSpeedDegPerSec;
    bool hasMoon;
    bool hasRings;
    std::array<float, 3> fallbackRgb;
};

struct PlanetState {
    float orbitAngle{0.0f};
    float rotationAngle{0.0f};
};

} // namespace solar

#endif // SOLAR_SYSTEM_PLANET_HPP
