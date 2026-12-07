// interaction.cpp - keyboard, mouse and info pop-up   [Member 4]
#include "interaction.h"
#include "common.h"
#include "scene_manager.h"
#include "journey.h"
#include "arrival.h"
#include "fishing.h"
#include "food.h"
#include "activities.h"
#include "sunset.h"
#include <vector>
#include <sstream>
#include <cstdlib>

void showInfo(const std::string& text) { app.info = text; app.infoTimer = 5.0f; }

// ------------------------------------------------------------ keyboard
void keyboardCallback(unsigned char key, int, int) {
    switch (key) {
        case 'n': case 'N': sceneNext();    break;
        case 'b': case 'B': scenePrev();    break;
        case 'r': case 'R': sceneRestart(); break;
        case ' ':           app.paused = !app.paused; break;
        case 'd': case 'D': app.sunsetTarget = false; break;
        case 's': case 'S': app.sunsetTarget = true;  break;
        case '1': case '2': case '3': case '4': case '5': case '6': sceneGoto(key - '1'); break;
        case 27:            glutLeaveMainLoop(); break;          // Esc
        default: break;
    }
    glutPostRedisplay();
}

void specialCallback(int key, int, int) {
    if (key == GLUT_KEY_RIGHT) sceneNext();
    if (key == GLUT_KEY_LEFT)  scenePrev();
    glutPostRedisplay();
}

// ------------------------------------------------------------ mouse
void mouseCallback(int button, int state, int mx, int my) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
    // window pixels -> world coordinates (takes the letter-boxed viewport into account)
    float wx = (mx - app.vpX) * (float)WORLD_W / app.vpW;
    float wy = (app.winH - my - app.vpY) * (float)WORLD_H / app.vpH;
    if (wx < 0 || wx > WORLD_W || wy < 0 || wy > WORLD_H) return;

    app.clickX = wx; app.clickY = wy; app.clickAge = 0.0f;

    std::string msg;
    bool hit = false;
    switch (app.scene) {
        case 0: hit = journeyClick(wx, wy, msg);    break;
        case 1: hit = arrivalClick(wx, wy, msg);    break;
        case 2: hit = fishingClick(wx, wy, msg);    break;
        case 3: hit = foodClick(wx, wy, msg);       break;
        case 4: hit = activitiesClick(wx, wy, msg); break;
        default: hit = sunsetClick(wx, wy, msg);    break;
    }
    if (hit) showInfo(msg);
}

void drawClickRipple() {
    if (app.clickAge > 0.6f) return;
    float u = app.clickAge / 0.6f;
    setColor(1, 1, 1, 0.9f * (1.0f - u));
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 32; ++i) { float a = i * PI_F / 16.0f; glVertex2f(app.clickX + cosf(a) * (6 + 34 * u), app.clickY + sinf(a) * (6 + 34 * u)); }
    glEnd();
}

// ------------------------------------------------------------ info box
static std::vector<std::string> wrapText(const std::string& s, void* font, float maxW) {
    std::vector<std::string> lines;
    std::istringstream iss(s);
    std::string word, cur;
    while (iss >> word) {
        std::string test = cur.empty() ? word : cur + " " + word;
        if (textWidth(test, font) > maxW && !cur.empty()) { lines.push_back(cur); cur = word; }
        else cur = test;
    }
    if (!cur.empty()) lines.push_back(cur);
    return lines;
}

void drawInfoBox() {
    if (app.infoTimer <= 0.0f || app.info.empty()) return;
    float a = clampf(app.infoTimer / 0.5f, 0.0f, 1.0f);
    void* font = GLUT_BITMAP_HELVETICA_18;
    std::vector<std::string> lines = wrapText(app.info, font, 560.0f);
    float bw = 620.0f, bh = 26.0f + lines.size() * 24.0f;
    float bx = (WORLD_W - bw) * 0.5f, by = WORLD_H - 62.0f - bh;
    setColor(0, 0, 0, 0.25f * a);  drawRect(bx + 4, by - 4, bw, bh);
    setColor(1, 1, 0.94f, 0.96f * a); drawRect(bx, by, bw, bh);
    setColor(0.0f, 0.45f, 0.35f, a);  drawRect(bx, by + bh - 5, bw, 5);
    setColor(0.08f, 0.2f, 0.25f, a);
    for (size_t i = 0; i < lines.size(); ++i)
        drawText(bx + 30, by + bh - 28.0f - i * 24.0f, lines[i], font);
    setColor(0.0f, 0.45f, 0.35f, a); drawText(bx + 10, by + bh - 28.0f, "i", GLUT_BITMAP_TIMES_ROMAN_24);
}
