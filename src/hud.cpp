#include "hud.hpp"

#include <cstdio>

namespace {

void beginHud2D() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 1920, 0, 1080);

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

void renderHud(const PlanetInfo& info, float speedMultiplier, bool paused) {
    beginHud2D();

    // Planet Info Panel (top-right)
    const float boxX = 1580.0f;
    const float boxY = 735.0f;
    const float boxW = 1885.0f;
    const float boxH = 1045.0f;

    glColor4f(0.02f, 0.06f, 0.16f, 0.78f);
    glBegin(GL_QUADS);
    glVertex2f(boxX, boxY);
    glVertex2f(boxW, boxY);
    glVertex2f(boxW, boxH);
    glVertex2f(boxX, boxH);
    glEnd();

    glColor4f(0.0f, 0.65f, 1.0f, 0.65f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(boxX, boxY);
    glVertex2f(boxW, boxY);
    glVertex2f(boxW, boxH);
    glVertex2f(boxX, boxH);
    glEnd();

    glColor3f(1.0f, 0.82f, 0.15f);
    drawText(1610.0f, 1005.0f, GLUT_BITMAP_HELVETICA_18, info.name);

    glColor4f(1.0f, 1.0f, 1.0f, 0.3f);
    glBegin(GL_LINES);
    glVertex2f(1605.0f, 990.0f);
    glVertex2f(1865.0f, 990.0f);
    glEnd();

    const float yBase = 955.0f;
    const float spacing = 56.0f;

    glColor3f(0.42f, 0.74f, 1.0f);
    drawText(1610.0f, yBase, GLUT_BITMAP_8_BY_13, "DIAMETER");
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(1610.0f, yBase - 18.0f, GLUT_BITMAP_9_BY_15, info.diameter);

    glColor3f(0.42f, 0.74f, 1.0f);
    drawText(1610.0f, yBase - spacing, GLUT_BITMAP_8_BY_13, "AVG TEMPERATURE");
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(1610.0f, yBase - spacing - 18.0f, GLUT_BITMAP_9_BY_15, info.avgTemperature);

    glColor3f(0.42f, 0.74f, 1.0f);
    drawText(1610.0f, yBase - spacing * 2.0f, GLUT_BITMAP_8_BY_13, "ORBITAL PERIOD");
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(1610.0f, yBase - spacing * 2.0f - 18.0f, GLUT_BITMAP_9_BY_15, info.orbitalPeriod);

    char simStatus[64];
    std::snprintf(
        simStatus,
        sizeof(simStatus),
        paused ? "PAUSED (%.1fx)" : "RUNNING (%.1fx)",
        static_cast<double>(speedMultiplier)
    );
    glColor3f(0.42f, 0.74f, 1.0f);
    drawText(1610.0f, yBase - spacing * 3.0f, GLUT_BITMAP_8_BY_13, "SIMULATION");
    glColor3f(paused ? 1.0f : 0.35f, paused ? 0.55f : 0.95f, paused ? 0.35f : 0.65f);
    drawText(1610.0f, yBase - spacing * 3.0f - 18.0f, GLUT_BITMAP_9_BY_15, simStatus);

    // Bottom Controls Bar
    glColor4f(0.0f, 0.0f, 0.0f, 0.82f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(1920.0f, 0.0f);
    glVertex2f(1920.0f, 42.0f);
    glVertex2f(0.0f, 42.0f);
    glEnd();

    glColor4f(0.0f, 0.65f, 1.0f, 0.45f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 42.0f);
    glVertex2f(1920.0f, 42.0f);
    glEnd();

    glColor3f(0.78f, 0.82f, 0.88f);
    drawText(
        24.0f,
        15.0f,
        GLUT_BITMAP_9_BY_15,
        "[0-8] FOCUS PLANET  |  [W/S] ELEVATION  |  [A/D] SPEED  |  [SPACE] PAUSE  |  [+/-] ZOOM  |  [ESC] EXIT"
    );

    endHud2D();
}
