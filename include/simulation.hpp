#ifndef SOLAR_SYSTEM_SIMULATION_HPP
#define SOLAR_SYSTEM_SIMULATION_HPP

#include <array>
#include <cstddef>
#include <string>
#include <vector>

#include "planet.hpp"

namespace solar {

constexpr float kPi = 3.14159265f;
constexpr std::size_t kStarCount = 2000U;
constexpr std::size_t kBodyCount = 9U; // 0 = Sun, 1..8 = Mercury..Neptune

constexpr float kMinSpeedMultiplier = 0.2f;
constexpr float kMaxSpeedMultiplier = 20.0f;
constexpr float kMinCameraElevation = 0.0f;
constexpr float kMaxCameraElevation = 1.5f;
constexpr float kMinCameraDistance = 2.5f;
constexpr float kMaxCameraDistance = 75.0f;
constexpr float kMaxDeltaSeconds = 0.1f;

struct Vec3 {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};
};

struct CameraPose {
    Vec3 eye{};
    Vec3 target{};
    Vec3 up{0.0f, 1.0f, 0.0f};
};

/**
 * Pure, OpenGL-independent Solar System simulation state and camera math.
 * Driven by real elapsed delta-time (dt) with deterministic starfield generation
 * and strict std::clamp bounds on all interactive controls.
 */
class SolarSystemSimulation {
public:
    SolarSystemSimulation();

    static const std::array<PlanetConfig, kBodyCount>& bodies();
    static std::vector<std::string> allTexturePaths();
    static float wrapAngle(float degrees);

    void step(float deltaSeconds);

    void togglePause();
    void setPaused(bool paused);
    void adjustElevation(float deltaRadians);
    void adjustSpeed(float deltaMultiplier);
    void zoomIn();
    void zoomOut();
    void selectBody(int index);

    Vec3 bodyPosition(int index) const;
    CameraPose computeCameraPose() const;

    const std::array<PlanetState, kBodyCount>& states() const { return states_; }
    const std::array<Vec3, kStarCount>& stars() const { return stars_; }
    const PlanetInfo& selectedInfo() const;

    int selectedBody() const { return selectedBody_; }
    float moonOrbitAngle() const { return moonOrbitAngle_; }
    float cameraDistance() const { return cameraDistance_; }
    float cameraElevation() const { return cameraElevation_; }
    float speedMultiplier() const { return speedMultiplier_; }
    bool isPaused() const { return paused_; }

private:
    std::array<PlanetState, kBodyCount> states_{};
    std::array<Vec3, kStarCount> stars_{};
    float moonOrbitAngle_{0.0f};
    int selectedBody_{0};
    float cameraDistance_{36.0f};
    float cameraElevation_{0.6f};
    float speedMultiplier_{1.0f};
    bool paused_{false};
};

} // namespace solar

#endif // SOLAR_SYSTEM_SIMULATION_HPP
