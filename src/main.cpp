#include <GL/freeglut.h>

#include <array>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <vector>

#include "bmp_image.hpp"
#include "hud.hpp"
#include "planet.hpp"
#include "simulation.hpp"
#include "texture_loader.hpp"

namespace {

solar::SolarSystemSimulation gSim;
std::array<GLuint, solar::kBodyCount> gBodyTextures{};
GLuint gMoonTexture = 0;
GLuint gRingTexture = 0;
GLUquadricObj* gQuadric = nullptr;

std::filesystem::path gExecutablePath;
int gWindowWidth = 1280;
int gWindowHeight = 720;
int gLastTimeMs = 0;

void drawStarfield() {
    glPushMatrix();
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(1.35f);

    glBegin(GL_POINTS);
    for (const auto& star : gSim.stars()) {
        glVertex3f(star.x, star.y, star.z);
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
        const float theta = 2.0f * solar::kPi * static_cast<float>(i) / static_cast<float>(segments);
        glVertex3f(distance * std::cos(theta), 0.0f, distance * std::sin(theta));
    }
    glEnd();

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void drawTexturedOrFallbackSphere(
    float radius,
    int slices,
    int stacks,
    GLuint textureId,
    const std::array<float, 3>& fallbackRgb
) {
    if (!gQuadric) {
        return;
    }
    if (textureId != 0U) {
        glColor3f(1.0f, 1.0f, 1.0f);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textureId);
        gluSphere(gQuadric, radius, slices, stacks);
        glDisable(GL_TEXTURE_2D);
    } else {
        glDisable(GL_TEXTURE_2D);
        glColor3f(fallbackRgb[0], fallbackRgb[1], fallbackRgb[2]);
        gluSphere(gQuadric, radius, slices, stacks);
    }
}

void drawPlanet(std::size_t index) {
    const auto& config = solar::SolarSystemSimulation::bodies()[index];
    const auto& state = gSim.states()[index];
    const GLuint textureId = gBodyTextures[index];

    glPushMatrix();
    drawOrbitPath(config.orbitRadius);

    glRotatef(state.orbitAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(config.orbitRadius, 0.0f, 0.0f);

    // Textured sphere (or fallback planet tint if texture unavailable)
    glPushMatrix();
    glRotatef(state.rotationAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    drawTexturedOrFallbackSphere(config.radius, 32, 32, textureId, config.fallbackRgb);
    glPopMatrix();

    // Earth's Moon
    if (config.hasMoon) {
        glPushMatrix();
        glRotatef(gSim.moonOrbitAngle(), 0.0f, 1.0f, 0.0f);
        glTranslatef(0.42f, 0.0f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        drawTexturedOrFallbackSphere(0.045f, 16, 16, gMoonTexture, {0.75f, 0.75f, 0.78f});
        glPopMatrix();
    }

    // Saturn's Rings
    if (config.hasRings) {
        glPushMatrix();
        glRotatef(22.0f, 1.0f, 0.0f, 0.0f);
        glDisable(GL_LIGHTING);
        if (gRingTexture != 0U) {
            glColor3f(1.0f, 1.0f, 1.0f);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, gRingTexture);
        } else {
            glDisable(GL_TEXTURE_2D);
            glColor3f(0.82f, 0.75f, 0.56f);
        }

        constexpr int ringSegments = 100;
        const float innerRadius = config.radius * 1.25f;
        const float outerRadius = config.radius * 2.25f;

        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= ringSegments; ++i) {
            const float angle = 2.0f * solar::kPi * static_cast<float>(i) / static_cast<float>(ringSegments);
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
    if (!gQuadric) {
        std::cerr << "[Renderer] Failed to allocate GLUquadricObj.\n";
    } else {
        gluQuadricDrawStyle(gQuadric, GLU_FILL);
        gluQuadricNormals(gQuadric, GLU_SMOOTH);
        gluQuadricTexture(gQuadric, GL_TRUE);
    }

    const auto& bodies = solar::SolarSystemSimulation::bodies();
    for (std::size_t i = 0; i < solar::kBodyCount; ++i) {
        const auto resolved = solar::resolveAssetPath(bodies[i].texturePath, gExecutablePath);
        gBodyTextures[i] = solar::loadBmpTexture(resolved);
    }
    gMoonTexture = solar::loadBmpTexture(solar::resolveAssetPath("assets/textures/moon.bmp", gExecutablePath));
    gRingTexture = solar::loadBmpTexture(solar::resolveAssetPath("assets/textures/saturn_ring.bmp", gExecutablePath));

    const GLfloat ambientLight[] = {0.12f, 0.12f, 0.14f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientLight);

    gLastTimeMs = glutGet(GLUT_ELAPSED_TIME);
}

void cleanupScene() {
    std::vector<GLuint> toDelete;
    for (GLuint id : gBodyTextures) {
        if (id != 0U) toDelete.push_back(id);
    }
    if (gMoonTexture != 0U) toDelete.push_back(gMoonTexture);
    if (gRingTexture != 0U) toDelete.push_back(gRingTexture);

    if (!toDelete.empty()) {
        glDeleteTextures(static_cast<GLsizei>(toDelete.size()), toDelete.data());
    }
    gBodyTextures.fill(0U);
    gMoonTexture = 0U;
    gRingTexture = 0U;

    if (gQuadric != nullptr) {
        gluDeleteQuadric(gQuadric);
        gQuadric = nullptr;
    }
}

void displayCallback() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    const solar::CameraPose cam = gSim.computeCameraPose();
    gluLookAt(
        cam.eye.x, cam.eye.y, cam.eye.z,
        cam.target.x, cam.target.y, cam.target.z,
        cam.up.x, cam.up.y, cam.up.z
    );

    drawStarfield();

    // Emissive Sun
    const auto& sunCfg = solar::SolarSystemSimulation::bodies()[0];
    const auto& sunState = gSim.states()[0];
    glPushMatrix();
    glDisable(GL_LIGHTING);
    glRotatef(sunState.rotationAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    drawTexturedOrFallbackSphere(sunCfg.radius, 36, 36, gBodyTextures[0], sunCfg.fallbackRgb);
    glEnable(GL_LIGHTING);
    glPopMatrix();

    setupSunLight();

    for (std::size_t i = 1; i < solar::kBodyCount; ++i) {
        drawPlanet(i);
    }

    solar::renderHud(
        gSim.selectedInfo(),
        gSim.speedMultiplier(),
        gSim.isPaused(),
        gWindowWidth,
        gWindowHeight
    );
    glutSwapBuffers();
}

void updateTimerCallback(int /*value*/) {
    const int nowMs = glutGet(GLUT_ELAPSED_TIME);
    const float dtSeconds = static_cast<float>(nowMs - gLastTimeMs) / 1000.0f;
    gLastTimeMs = nowMs;

    gSim.step(dtSeconds);
    glutPostRedisplay();
    glutTimerFunc(16, updateTimerCallback, 0);
}

void reshapeCallback(int width, int height) {
    gWindowWidth = (width > 0) ? width : 1;
    gWindowHeight = (height > 0) ? height : 1;

    glViewport(0, 0, gWindowWidth, gWindowHeight);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(
        45.0,
        static_cast<double>(gWindowWidth) / static_cast<double>(gWindowHeight),
        1.0,
        220.0
    );
    glMatrixMode(GL_MODELVIEW);
}

void keyboardCallback(unsigned char key, int /*x*/, int /*y*/) {
    constexpr float elevationStep = 0.05f;
    constexpr float speedStep = 0.2f;

    if (key == 27) {
        glutLeaveMainLoop();
        return;
    } else if (key == ' ') {
        gSim.togglePause();
    } else if (key == 'W' || key == 'w') {
        gSim.adjustElevation(elevationStep);
    } else if (key == 'S' || key == 's') {
        gSim.adjustElevation(-elevationStep);
    } else if (key == 'D' || key == 'd') {
        gSim.adjustSpeed(speedStep);
    } else if (key == 'A' || key == 'a') {
        gSim.adjustSpeed(-speedStep);
    } else if (key == '+' || key == '=') {
        gSim.zoomIn();
    } else if (key == '-') {
        gSim.zoomOut();
    } else if (key >= '0' && key <= '8') {
        gSim.selectBody(key - '0');
    }

    glutPostRedisplay();
}

int verifyAllAssetsHeadless(const std::filesystem::path& execPath) {
    const auto paths = solar::SolarSystemSimulation::allTexturePaths();
    std::size_t okCount = 0;

    for (const auto& relPath : paths) {
        const auto resolved = solar::resolveAssetPath(relPath, execPath);
        const auto loaded = solar::loadBmpFromFile(resolved);
        if (!loaded.ok) {
            std::cerr << "[FAIL] " << relPath << " -> " << loaded.error << '\n';
            return 1;
        }
        std::cout << "[OK] " << relPath << " (" << loaded.image.width << "x"
                  << loaded.image.height << ", " << loaded.image.bgrPixels.size() << " bytes)\n";
        ++okCount;
    }

    std::cout << "Verified " << okCount << "/" << paths.size() << " BMP planetary textures successfully.\n";
    return 0;
}

void printUsage(const char* progName) {
    std::cout << "Usage: " << progName << " [--verify-assets | --help]\n"
              << "  --verify-assets   Validate all 11 BMP planetary textures headlessly and exit.\n"
              << "  --help            Show this usage message.\n";
}

} // namespace

int main(int argc, char** argv) {
    gExecutablePath = (argc > 0 && argv[0] != nullptr) ? std::filesystem::path(argv[0]) : std::filesystem::path{};

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--help") == 0 || std::strcmp(argv[i], "-h") == 0) {
            printUsage(argv[0]);
            return 0;
        }
        if (std::strcmp(argv[i], "--verify-assets") == 0) {
            return verifyAllAssetsHeadless(gExecutablePath);
        }
    }

    glutInit(&argc, argv);
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(gWindowWidth, gWindowHeight);
    glutCreateWindow("OpenGL 3D Solar System Simulation");

    initScene();

    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutTimerFunc(16, updateTimerCallback, 0);
    glutKeyboardFunc(keyboardCallback);

    glutMainLoop();
    cleanupScene();
    return 0;
}
