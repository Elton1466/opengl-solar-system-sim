#include <GL/glut.h>

#include <array>
#include <cmath>
#include <cstdlib>

#include "hud.hpp"
#include "planet.hpp"
#include "texture_loader.hpp"

namespace {

constexpr float kPi = 3.14159265f;
constexpr int kStarCount = 2000;
constexpr int kBodyCount = 9; // 0 = Sun, 1..8 = Mercury..Neptune

const std::array<PlanetConfig, kBodyCount> kBodies = {{
    {{"SUN", "1,392,700 km", "5,505 C", "System Center"}, "assets/textures/sun.bmp", 2.0f, 0.0f, 0.0f, 0.25f, false, false},
    {{"MERCURY", "4,879 km", "167 C", "88 days"}, "assets/textures/mercury.bmp", 0.08f, 3.0f, 4.1f, 1.0f, false, false},
    {{"VENUS", "12,104 km", "464 C", "225 days"}, "assets/textures/venus.bmp", 0.14f, 4.5f, 1.6f, -0.5f, false, false},
    {{"EARTH", "12,742 km", "15 C", "365 days"}, "assets/textures/earth.bmp", 0.16f, 6.0f, 1.0f, 4.0f, true, false},
    {{"MARS", "6,779 km", "-65 C", "687 days"}, "assets/textures/mars.bmp", 0.10f, 7.5f, 0.5f, 3.8f, false, false},
    {{"JUPITER", "139,820 km", "-110 C", "12 years"}, "assets/textures/jupiter.bmp", 0.85f, 13.0f, 0.08f, 9.8f, false, false},
    {{"SATURN", "116,460 km", "-140 C", "29 years"}, "assets/textures/saturn.bmp", 0.70f, 18.0f, 0.03f, 9.0f, false, true},
    {{"URANUS", "50,724 km", "-195 C", "84 years"}, "assets/textures/uranus.bmp", 0.35f, 23.0f, 0.01f, 5.5f, false, false},
    {{"NEPTUNE", "49,244 km", "-201 C", "165 years"}, "assets/textures/neptune.bmp", 0.34f, 28.0f, 0.006f, 6.0f, false, false},
}};

std::array<PlanetState, kBodyCount> gStates{};
std::array<std::array<float, 3>, kStarCount> gStars{};

GLuint gMoonTexture = 0;
GLuint gRingTexture = 0;
float gMoonOrbit = 0.0f;

int gSelectedBody = 0;
float gCameraDistance = 36.0f;
float gCameraElevation = 0.6f;
float gSpeedMultiplier = 1.0f;
bool gPaused = false;

GLUquadricObj* gQuadric = nullptr;

float wrapAngle(float angle) {
    while (angle >= 360.0f) angle -= 360.0f;
    while (angle < 0.0f) angle += 360.0f;
    return angle;
}

void drawStarfield() {
    glPushMatrix();
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(1.35f);

    glBegin(GL_POINTS);
    for (const auto& star : gStars) {
        glVertex3f(star[0], star[1], star[2]);
    }
    glEnd();

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void setupSunLight() {
    glEnable(GL_LIGHT0);
    const GLfloat diffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat position[] = {0.0f, 0.0f, 0.0f, 1.0f};

    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, position);
}

void drawOrbitPath(float distance) {
    glPushMatrix();
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.45f, 0.50f, 0.58f);

    constexpr int segments = 180;
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        const float theta = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(segments);
        glVertex3f(distance * std::cos(theta), 0.0f, distance * std::sin(theta));
    }
    glEnd();

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void drawPlanet(const PlanetConfig& config, const PlanetState& state) {
    glPushMatrix();
    drawOrbitPath(config.orbitRadius);

    glRotatef(state.orbitAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(config.orbitRadius, 0.0f, 0.0f);

    // Textured sphere
    glPushMatrix();
    glRotatef(state.rotationAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, state.textureId);
    gluSphere(gQuadric, config.radius, 32, 32);
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();

    // Earth's Moon
    if (config.hasMoon) {
        glPushMatrix();
        glRotatef(gMoonOrbit, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.42f, 0.0f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        glColor3f(1.0f, 1.0f, 1.0f);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, gMoonTexture);
        gluSphere(gQuadric, 0.045f, 16, 16);
        glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    }

    // Saturn's Rings
    if (config.hasRings) {
        glPushMatrix();
        glRotatef(22.0f, 1.0f, 0.0f, 0.0f);
        glDisable(GL_LIGHTING);
        glColor3f(1.0f, 1.0f, 1.0f);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, gRingTexture);

        constexpr int ringSegments = 100;
        const float innerRadius = config.radius * 1.25f;
        const float outerRadius = config.radius * 2.25f;

        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= ringSegments; ++i) {
            const float angle = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(ringSegments);
            const float cosA = std::cos(angle);
            const float sinA = std::sin(angle);
            const float v = static_cast<float>(i) / static_cast<float>(ringSegments);

            glTexCoord2f(0.0f, v);
            glVertex3f(innerRadius * cosA, 0.0f, innerRadius * sinA);

            glTexCoord2f(1.0f, v);
            glVertex3f(outerRadius * cosA, 0.0f, outerRadius * sinA);
        }
        glEnd();

        glDisable(GL_TEXTURE_2D);
        glEnable(GL_LIGHTING);
        glPopMatrix();
    }

    glPopMatrix();
}

void initScene() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    glEnable(GL_TEXTURE_2D);

    gQuadric = gluNewQuadric();
    gluQuadricDrawStyle(gQuadric, GLU_FILL);
    gluQuadricNormals(gQuadric, GLU_SMOOTH);
    gluQuadricTexture(gQuadric, GL_TRUE);

    for (int i = 0; i < kBodyCount; ++i) {
        gStates[i].textureId = loadBmpTexture(kBodies[i].texturePath);
    }
    gMoonTexture = loadBmpTexture("assets/textures/moon.bmp");
    gRingTexture = loadBmpTexture("assets/textures/saturn_ring.bmp");

    const GLfloat ambientLight[] = {0.12f, 0.12f, 0.14f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientLight);

    std::srand(42);
    for (int i = 0; i < kStarCount; ++i) {
        const float theta = 2.0f * kPi * static_cast<float>(std::rand() % 1000) / 1000.0f;
        const float phi = std::acos(2.0f * static_cast<float>(std::rand() % 1000) / 1000.0f - 1.0f);
        constexpr float radius = 92.0f;
        gStars[i] = {
            radius * std::sin(phi) * std::cos(theta),
            radius * std::sin(phi) * std::sin(theta),
            radius * std::cos(phi)
        };
    }
}

void displayCallback() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float targetX = 0.0f;
    float targetZ = 0.0f;
    if (gSelectedBody > 0 && gSelectedBody < kBodyCount) {
        const float rad = gStates[gSelectedBody].orbitAngle * (kPi / 180.0f);
        const float dist = kBodies[gSelectedBody].orbitRadius;
        targetX = dist * std::cos(rad);
        targetZ = -dist * std::sin(rad);
    }

    const float camY = gCameraDistance * std::sin(gCameraElevation);
    const float camZ = gCameraDistance * std::cos(gCameraElevation);

    gluLookAt(
        targetX, camY, targetZ + camZ,
        targetX, 0.0f, targetZ,
        0.0f, 1.0f, 0.0f
    );

    drawStarfield();

    // Emissive Sun
    glPushMatrix();
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, gStates[0].textureId);
    glRotatef(gStates[0].rotationAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluSphere(gQuadric, kBodies[0].radius, 36, 36);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glPopMatrix();

    setupSunLight();

    for (int i = 1; i < kBodyCount; ++i) {
        drawPlanet(kBodies[i], gStates[i]);
    }

    renderHud(kBodies[gSelectedBody].info, gSpeedMultiplier, gPaused);
    glutSwapBuffers();
}

void updateTimerCallback(int /*value*/) {
    if (!gPaused) {
        for (int i = 0; i < kBodyCount; ++i) {
            gStates[i].orbitAngle = wrapAngle(gStates[i].orbitAngle + kBodies[i].orbitSpeed * gSpeedMultiplier);
            gStates[i].rotationAngle = wrapAngle(gStates[i].rotationAngle + kBodies[i].rotationSpeed * gSpeedMultiplier);
        }
        gMoonOrbit = wrapAngle(gMoonOrbit + 13.0f * gSpeedMultiplier);
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateTimerCallback, 0);
}

void reshapeCallback(int width, int height) {
    if (height == 0) {
        height = 1;
    }
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, static_cast<double>(width) / static_cast<double>(height), 1.0, 220.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboardCallback(unsigned char key, int /*x*/, int /*y*/) {
    constexpr float angleStep = 0.05f;
    constexpr float zoomFactor = 0.1f;

    if (key == 27) {
        std::exit(0);
    } else if (key == ' ') {
        gPaused = !gPaused;
    } else if ((key == 'W' || key == 'w') && gCameraElevation < 1.5f) {
        gCameraElevation += angleStep;
    } else if ((key == 'S' || key == 's') && gCameraElevation > 0.0f) {
        gCameraElevation -= angleStep;
    } else if ((key == 'D' || key == 'd') && gSpeedMultiplier < 20.0f) {
        gSpeedMultiplier += 0.2f;
    } else if ((key == 'A' || key == 'a') && gSpeedMultiplier > 0.2f) {
        gSpeedMultiplier -= 0.2f;
    } else if ((key == '+' || key == '=') && gCameraDistance > 2.5f) {
        gCameraDistance *= (1.0f - zoomFactor);
    } else if (key == '-' && gCameraDistance < 75.0f) {
        gCameraDistance *= (1.0f + zoomFactor);
    } else if (key >= '0' && key <= '8') {
        gSelectedBody = key - '0';
        gCameraDistance = (gSelectedBody == 0) ? 36.0f : 4.2f;
    }

    glutPostRedisplay();
}

} // namespace

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("OpenGL 3D Solar System Simulation");

    initScene();

    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutTimerFunc(16, updateTimerCallback, 0);
    glutKeyboardFunc(keyboardCallback);

    glutMainLoop();
    return 0;
}
