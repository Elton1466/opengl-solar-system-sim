#ifndef SOLAR_SYSTEM_HUD_HPP
#define SOLAR_SYSTEM_HUD_HPP

#include "planet.hpp"

namespace solar {

/**
 * Render the 2D orthographic telemetry panel and bottom controls bar anchored
 * to the live viewport dimensions so bitmap text remains readable at any size.
 */
void renderHud(
    const PlanetInfo& info,
    float speedMultiplier,
    bool paused,
    int windowWidth,
    int windowHeight
);

} // namespace solar

#endif // SOLAR_SYSTEM_HUD_HPP
