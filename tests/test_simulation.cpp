#include "simulation.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

namespace {

bool approxEqual(float a, float b, float eps = 1e-3f) {
    return std::fabs(a - b) <= eps;
}

void testWrapAngleAndOrbitalStep() {
    assert(approxEqual(solar::SolarSystemSimulation::wrapAngle(370.0f), 10.0f));
    assert(approxEqual(solar::SolarSystemSimulation::wrapAngle(-30.0f), 330.0f));

    solar::SolarSystemSimulation sim;
    // Step 1/60s at 1.0x speed
    sim.step(1.0f / 60.0f);

    // Mercury orbitSpeed = 4.1 deg/tick -> ~4.1 deg after 1/60s
    assert(approxEqual(sim.states()[1].orbitAngle, 4.1f, 0.05f));
    // Venus has retrograde axial spin (-0.5 deg/tick -> wraps to 359.5 deg)
    assert(approxEqual(sim.states()[2].rotationAngle, 359.5f, 0.05f));
    // Moon advances 13.0 deg/tick
    assert(approxEqual(sim.moonOrbitAngle(), 13.0f, 0.05f));

    // Paused simulation freezes all angles
    const float frozenEarthOrbit = sim.states()[3].orbitAngle;
    sim.togglePause();
    assert(sim.isPaused());
    sim.step(0.05f);
    assert(approxEqual(sim.states()[3].orbitAngle, frozenEarthOrbit, 1e-6f));
}

void testClampControlsPreventFloatDriftBug() {
    solar::SolarSystemSimulation sim;

    // Regression test: legacy IEEE 754 drift dropped gSpeedMultiplier to ~2.98e-8 (0.0x)
    for (int i = 0; i < 20; ++i) {
        sim.adjustSpeed(-0.2f);
    }
    assert(approxEqual(sim.speedMultiplier(), solar::kMinSpeedMultiplier, 1e-6f));

    for (int i = 0; i < 150; ++i) {
        sim.adjustSpeed(0.2f);
    }
    assert(approxEqual(sim.speedMultiplier(), solar::kMaxSpeedMultiplier, 1e-6f));

    // Regression test: elevation must never become negative or exceed 1.5 rad
    for (int i = 0; i < 40; ++i) {
        sim.adjustElevation(-0.05f);
    }
    assert(approxEqual(sim.cameraElevation(), solar::kMinCameraElevation, 1e-6f));

    for (int i = 0; i < 60; ++i) {
        sim.adjustElevation(0.05f);
    }
    assert(approxEqual(sim.cameraElevation(), solar::kMaxCameraElevation, 1e-6f));

    // Zoom clamping bounds
    for (int i = 0; i < 60; ++i) {
        sim.zoomOut();
    }
    assert(approxEqual(sim.cameraDistance(), solar::kMaxCameraDistance, 1e-4f));

    for (int i = 0; i < 60; ++i) {
        sim.zoomIn();
    }
    assert(approxEqual(sim.cameraDistance(), solar::kMinCameraDistance, 1e-4f));
}

void testCameraTrackingAndStarfieldGeometry() {
    solar::SolarSystemSimulation sim;

    // Verify all 2,000 stars lie on the sphere of radius 92.0f
    for (const auto& star : sim.stars()) {
        const float r = std::sqrt(star.x * star.x + star.y * star.y + star.z * star.z);
        assert(approxEqual(r, 92.0f, 1e-2f));
    }

    // Track Earth (index 3, orbitRadius = 6.0f) at orbitAngle = 0 -> (6.0, 0, 0)
    sim.selectBody(3);
    assert(sim.selectedBody() == 3);
    assert(approxEqual(sim.cameraDistance(), 4.2f, 1e-4f));
    const auto pos = sim.bodyPosition(3);
    assert(approxEqual(pos.x, 6.0f, 1e-4f));
    assert(approxEqual(pos.z, 0.0f, 1e-4f));

    const auto cam = sim.computeCameraPose();
    assert(approxEqual(cam.target.x, pos.x, 1e-4f));
    assert(approxEqual(cam.eye.x, pos.x, 1e-4f));

    // Invalid body selection is safely ignored
    sim.selectBody(99);
    assert(sim.selectedBody() == 3);
}

} // namespace

int main() {
    testWrapAngleAndOrbitalStep();
    testClampControlsPreventFloatDriftBug();
    testCameraTrackingAndStarfieldGeometry();
    std::cout << "[PASS] test_simulation\n";
    return 0;
}
