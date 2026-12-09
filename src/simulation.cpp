#include "simulation.hpp"

#include <algorithm>
#include <cmath>
#include <random>

namespace solar {

namespace {

// Angular rates expressed in degrees per second (scaled from 60 Hz reference pacing).
constexpr float kRefFps = 60.0f;
constexpr float kMoonOrbitSpeedDegPerSec = 13.0f * kRefFps;
constexpr float kStarfieldRadius = 92.0f;
constexpr float kZoomFactor = 0.1f;

const std::array<PlanetConfig, kBodyCount> kBodies = {{
    {{"SUN", "1,392,700 km", "5,505 C", "System Center"}, "assets/textures/sun.bmp", 2.0f, 0.0f, 0.0f, 0.25f * kRefFps, false, false, {1.0f, 0.85f, 0.25f}},
    {{"MERCURY", "4,879 km", "167 C", "88 days"}, "assets/textures/mercury.bmp", 0.08f, 3.0f, 4.1f * kRefFps, 1.0f * kRefFps, false, false, {0.68f, 0.66f, 0.64f}},
    {{"VENUS", "12,104 km", "464 C", "225 days"}, "assets/textures/venus.bmp", 0.14f, 4.5f, 1.6f * kRefFps, -0.5f * kRefFps, false, false, {0.88f, 0.74f, 0.48f}},
    {{"EARTH", "12,742 km", "15 C", "365 days"}, "assets/textures/earth.bmp", 0.16f, 6.0f, 1.0f * kRefFps, 4.0f * kRefFps, true, false, {0.20f, 0.52f, 0.88f}},
    {{"MARS", "6,779 km", "-65 C", "687 days"}, "assets/textures/mars.bmp", 0.10f, 7.5f, 0.5f * kRefFps, 3.8f * kRefFps, false, false, {0.82f, 0.36f, 0.22f}},
    {{"JUPITER", "139,820 km", "-110 C", "12 years"}, "assets/textures/jupiter.bmp", 0.85f, 13.0f, 0.08f * kRefFps, 9.8f * kRefFps, false, false, {0.84f, 0.68f, 0.52f}},
    {{"SATURN", "116,460 km", "-140 C", "29 years"}, "assets/textures/saturn.bmp", 0.70f, 18.0f, 0.03f * kRefFps, 9.0f * kRefFps, false, true, {0.86f, 0.78f, 0.54f}},
    {{"URANUS", "50,724 km", "-195 C", "84 years"}, "assets/textures/uranus.bmp", 0.35f, 23.0f, 0.01f * kRefFps, 5.5f * kRefFps, false, false, {0.58f, 0.85f, 0.90f}},
    {{"NEPTUNE", "49,244 km", "-201 C", "165 years"}, "assets/textures/neptune.bmp", 0.34f, 28.0f, 0.006f * kRefFps, 6.0f * kRefFps, false, false, {0.24f, 0.42f, 0.90f}},
}};

} // namespace

SolarSystemSimulation::SolarSystemSimulation() {
    // Uniform spherical distribution using modern C++17 <random>.
    std::mt19937 rng(42U);
    std::uniform_real_distribution<float> distTheta(0.0f, 2.0f * kPi);
    std::uniform_real_distribution<float> distCosPhi(-1.0f, 1.0f);

    for (std::size_t i = 0; i < kStarCount; ++i) {
        const float theta = distTheta(rng);
        const float cosPhi = distCosPhi(rng);
        const float sinPhi = std::sqrt(std::max(0.0f, 1.0f - cosPhi * cosPhi));
        stars_[i] = {
            kStarfieldRadius * sinPhi * std::cos(theta),
            kStarfieldRadius * sinPhi * std::sin(theta),
            kStarfieldRadius * cosPhi
        };
    }
}

const std::array<PlanetConfig, kBodyCount>& SolarSystemSimulation::bodies() {
    return kBodies;
}

std::vector<std::string> SolarSystemSimulation::allTexturePaths() {
    std::vector<std::string> paths;
    paths.reserve(kBodyCount + 2U);
    for (const auto& body : kBodies) {
        paths.emplace_back(body.texturePath);
    }
    paths.emplace_back("assets/textures/moon.bmp");
    paths.emplace_back("assets/textures/saturn_ring.bmp");
    return paths;
}

float SolarSystemSimulation::wrapAngle(float degrees) {
    float wrapped = std::fmod(degrees, 360.0f);
    if (wrapped < 0.0f) {
        wrapped += 360.0f;
    }
    return wrapped;
}

void SolarSystemSimulation::step(float deltaSeconds) {
    if (paused_ || deltaSeconds <= 0.0f) {
        return;
    }

    const float clampedDt = std::min(deltaSeconds, kMaxDeltaSeconds);
    for (std::size_t i = 0; i < kBodyCount; ++i) {
        states_[i].orbitAngle = wrapAngle(
            states_[i].orbitAngle + kBodies[i].orbitSpeedDegPerSec * speedMultiplier_ * clampedDt
        );
        states_[i].rotationAngle = wrapAngle(
            states_[i].rotationAngle + kBodies[i].rotationSpeedDegPerSec * speedMultiplier_ * clampedDt
        );
    }
    moonOrbitAngle_ = wrapAngle(moonOrbitAngle_ + kMoonOrbitSpeedDegPerSec * speedMultiplier_ * clampedDt);
}

void SolarSystemSimulation::togglePause() {
    paused_ = !paused_;
}

void SolarSystemSimulation::setPaused(bool paused) {
    paused_ = paused;
}

void SolarSystemSimulation::adjustElevation(float deltaRadians) {
    cameraElevation_ = std::clamp(cameraElevation_ + deltaRadians, kMinCameraElevation, kMaxCameraElevation);
}

void SolarSystemSimulation::adjustSpeed(float deltaMultiplier) {
    speedMultiplier_ = std::clamp(speedMultiplier_ + deltaMultiplier, kMinSpeedMultiplier, kMaxSpeedMultiplier);
}

void SolarSystemSimulation::zoomIn() {
    cameraDistance_ = std::clamp(cameraDistance_ * (1.0f - kZoomFactor), kMinCameraDistance, kMaxCameraDistance);
}

void SolarSystemSimulation::zoomOut() {
    cameraDistance_ = std::clamp(cameraDistance_ * (1.0f + kZoomFactor), kMinCameraDistance, kMaxCameraDistance);
}

void SolarSystemSimulation::selectBody(int index) {
    if (index < 0 || index >= static_cast<int>(kBodyCount)) {
        return;
    }
    selectedBody_ = index;
    cameraDistance_ = (selectedBody_ == 0) ? 36.0f : 4.2f;
}

Vec3 SolarSystemSimulation::bodyPosition(int index) const {
    if (index <= 0 || index >= static_cast<int>(kBodyCount)) {
        return {0.0f, 0.0f, 0.0f};
    }
    const auto idx = static_cast<std::size_t>(index);
    const float rad = states_[idx].orbitAngle * (kPi / 180.0f);
    const float dist = kBodies[idx].orbitRadius;
    // Matches OpenGL right-handed glRotatef(+Y) * glTranslatef(dist, 0, 0).
    return {dist * std::cos(rad), 0.0f, -dist * std::sin(rad)};
}

CameraPose SolarSystemSimulation::computeCameraPose() const {
    const Vec3 target = bodyPosition(selectedBody_);
    const float camY = cameraDistance_ * std::sin(cameraElevation_);
    const float camZ = cameraDistance_ * std::cos(cameraElevation_);
    return {
        {target.x, camY, target.z + camZ},
        target,
        {0.0f, 1.0f, 0.0f}
    };
}

const PlanetInfo& SolarSystemSimulation::selectedInfo() const {
    return kBodies[static_cast<std::size_t>(selectedBody_)].info;
}

} // namespace solar
