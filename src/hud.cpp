#include "hud.hpp"

#include <GL/glut.h>

#include <algorithm>
#include <cstdio>

namespace solar {

namespace {

void beginHud2D(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, static_cast<double>(width), 0.0, static_cast<double>(height));

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void endHud2D() {
    glDisable(GL_BLEND);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void drawText(float x, float y, void* font, const char* text) {
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(font, *text);
        ++text;
    }
}

} // namespace

void renderHud(
    const PlanetInfo& info,
    float speedMultiplier,
    bool paused,
    int windowWidth,
    int windowHeight
) {
    const int safeW = std::max(windowWidth, 320);
    const int safeH = std::max(windowHeight, 240);
    const float fw = static_cast<float>(safeW);
    const float fh = static_cast<float>(safeH);

    beginHud2D(safeW, safeH);

    // Responsive top-right telemetry panel in physical pixel coordinates
    const float margin = 20.0f;
    const float panelW = 280.0f;
    const float panelH = 265.0f;
    const float boxRight = fw - margin;
    const float boxLeft = std::max(margin, boxRight - panelW);
    const float boxTop = fh - margin;
    const float boxBottom = std::max(48.0f, boxTop - panelH);

    glColor4f(0.02f, 0.06f, 0.16f, 0.80f);
    glBegin(GL_QUADS);
    glVertex2f(boxLeft, boxBottom);
    glVertex2f(boxRight, boxBottom);
    glVertex2f(boxRight, boxTop);
    glVertex2f(boxLeft, boxTop);
    glEnd();

    glColor4f(0.0f, 0.65f, 1.0f, 0.68f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(boxLeft, boxBottom);
    glVertex2f(boxRight, boxBottom);
    glVertex2f(boxRight, boxTop);
    glVertex2f(boxLeft, boxTop);
    glEnd();

    const float textX = boxLeft + 18.0f;
    glColor3f(1.0f, 0.82f, 0.15f);
    drawText(textX, boxTop - 30.0f, GLUT_BITMAP_HELVETICA_18, info.name);

    glColor4f(1.0f, 1.0f, 1.0f, 0.30f);
    glBegin(GL_LINES);
    glVertex2f(boxLeft + 14.0f, boxTop - 42.0f);
    glVertex2f(boxRight - 14.0f, boxTop - 42.0f);
    glEnd();

    const float yBase = boxTop - 68.0f;
    const float spacing = 48.0f;

    glColor3f(0.42f, 0.74f, 1.0f);
    drawText(textX, yBase, GLUT_BITMAP_8_BY_13, "DIAMETER");
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(textX, yBase - 18.0f, GLUT_BITMAP_9_BY_15, info.diameter);

    glColor3f(0.42f, 0.74f, 1.0f);
    drawText(textX, yBase - spacing, GLUT_BITMAP_8_BY_13, "AVG TEMPERATURE");
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(textX, yBase - spacing - 18.0f, GLUT_BITMAP_9_BY_15, info.avgTemperature);

    glColor3f(0.42f, 0.74f, 1.0f);
    drawText(textX, yBase - spacing * 2.0f, GLUT_BITMAP_8_BY_13, "ORBITAL PERIOD");
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(textX, yBase - spacing * 2.0f - 18.0f, GLUT_BITMAP_9_BY_15, info.orbitalPeriod);

    char simStatus[64];
    std::snprintf(
        simStatus,
        sizeof(simStatus),
        paused ? "PAUSED (%.1fx)" : "RUNNING (%.1fx)",
        static_cast<double>(speedMultiplier)
    );
    glColor3f(0.42f, 0.74f, 1.0f);
    drawText(textX, yBase - spacing * 3.0f, GLUT_BITMAP_8_BY_13, "SIMULATION");
    glColor3f(paused ? 1.0f : 0.35f, paused ? 0.55f : 0.95f, paused ? 0.35f : 0.65f);
    drawText(textX, yBase - spacing * 3.0f - 18.0f, GLUT_BITMAP_9_BY_15, simStatus);

    // Responsive bottom controls bar
    const float barHeight = 36.0f;
    glColor4f(0.0f, 0.0f, 0.0f, 0.82f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(fw, 0.0f);
    glVertex2f(fw, barHeight);
    glVertex2f(0.0f, barHeight);
    glEnd();

    glColor4f(0.0f, 0.65f, 1.0f, 0.45f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, barHeight);
    glVertex2f(fw, barHeight);
    glEnd();

    glColor3f(0.78f, 0.82f, 0.88f);
    const char* controlsLabel = (safeW >= 900)
        ? "[0-8] FOCUS PLANET  |  [W/S] ELEVATION  |  [A/D] SPEED  |  [SPACE] PAUSE  |  [+/-] ZOOM  |  [ESC] EXIT"
        : "[0-8] FOCUS | [W/S] TILT | [A/D] SPEED | [SPACE] PAUSE | [+/-] ZOOM | [ESC] EXIT";
    drawText(16.0f, 12.0f, GLUT_BITMAP_8_BY_13, controlsLabel);

    endHud2D();
}

} // namespace solar
