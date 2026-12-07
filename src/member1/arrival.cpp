// arrival.cpp - Scene 2: Welcome to Cox's Bazar   [Member 1]
#include "arrival.h"
#include "beach.h"

static const float FINAL_X[4] = { 560, 500, 440, 380 };     // dad, mom, Rafi, sister
static const float GAP[4]     = { 0, 60, 120, 180 };

static float personX(int i) {
    float x = -70.0f - GAP[i] + 130.0f * app.sceneTime;
    return x > FINAL_X[i] ? FINAL_X[i] : x;
}

void arrivalDraw() {
    const float mix = skyMix();
    const float t = app.sceneTime;

    drawBeachBackdrop(mix);

    // resort and palm trees
    drawResort(700, 150, 1.0f, mix);
    drawPalmTree(60, 95, 1.2f);
    drawPalmTree(150, 130, 0.9f);
    drawPalmTree(665, 140, 1.0f);
    drawPalmTree(985, 105, 1.1f);

    // welcome sign
    setColor(0.45f, 0.30f, 0.15f); drawRect(300, 70, 12, 130); drawRect(548, 70, 12, 130);
    setColor(1, 1, 1);             drawRect(266, 176, 328, 88);
    setColor(0.0f, 0.42f, 0.38f);  drawRect(272, 182, 316, 76);
    setColor(1.0f, 0.85f, 0.3f);   drawRect(272, 182, 316, 4); drawRect(272, 254, 316, 4);
    setColor(1, 1, 1);
    drawTextCentered(430, 238, "WELCOME TO", GLUT_BITMAP_HELVETICA_18);
    drawTextCentered(430, 214, "COX'S BAZAR", GLUT_BITMAP_TIMES_ROMAN_24);
    drawTextCentered(430, 193, "on the Bay of Bengal", GLUT_BITMAP_HELVETICA_12);
    for (int i = 0; i < 9; ++i) {                                  // twinkling bulbs
        bool on = ((int)(app.time * 3.0f) + i) % 2 == 0;
        setColor(on ? 1.0f : 0.6f, on ? 0.9f : 0.5f, 0.3f); drawCircle(284 + i * 36.0f, 266, 4, 10);
    }
    drawFlag(615, 70, 150, 62, 38);

    // the family arrives
    PersonLook looks[4] = { lookDad(), lookMom(), lookRafi(), lookSister() };
    float sc[4] = { 1.22f, 1.12f, 1.10f, 0.85f };
    for (int i = 0; i < 4; ++i) {
        float x = personX(i);
        bool walking = x < FINAL_X[i] - 0.01f;
        float arm = 0.0f;
        if (!walking && i == 2) arm = 100.0f + sinf(app.time * 3.0f) * 6.0f;   // Rafi points at the sea
        if (!walking && i == 3) arm = 150.0f + sinf(app.time * 8.0f) * 20.0f;  // sister waves
        drawPerson(x, 55 - i * 3.0f, sc[i], looks[i], walking ? app.time * 9.0f + i : 0.0f, true, false, arm);
    }
    if (t > 5.2f) {
        float a = smooth01((t - 5.2f) / 0.6f);
        setColor(1, 1, 1, 0.95f * a); drawEllipse(430, 300, 92, 20, 28);
        drawTriangle(415, 284, 435, 284, 428, 268);
        setColor(0.0f, 0.4f, 0.4f, a); drawTextCentered(430, 294, "Wow! The Bay of Bengal!", GLUT_BITMAP_HELVETICA_18);
    }
}

bool arrivalClick(float wx, float wy, std::string& info) {
    if (pointInRect(wx, wy, 266, 70, 328, 200)) {
        info = "Cox's Bazar is a famous seaside town in south-eastern Bangladesh, known for its very long sandy beach.";
        return true;
    }
    if (pointInRect(wx, wy, 700, 150, 270, 240)) {
        info = "Hotels and resorts welcome tourists and create jobs for local people.";
        return true;
    }
    if (pointInRect(wx, wy, 20, 90, 180, 230) || pointInRect(wx, wy, 640, 130, 60, 240) || pointInRect(wx, wy, 950, 100, 50, 230)) {
        info = "Coconut palms give shade and fresh coconut water, and help protect the shore.";
        return true;
    }
    if (pointInRect(wx, wy, 0, SHORE_Y - 20, WORLD_W, HORIZON_Y - SHORE_Y + 20)) {
        info = "The Bay of Bengal is part of the Indian Ocean. Its coast supports the livelihoods of many families.";
        return true;
    }
    return false;
}

const char* arrivalCaption() {
    if (app.sceneTime < 5.0f) return "After a long journey the family arrives in Cox's Bazar and sees the Bay of Bengal.";
    return "Welcome to Cox's Bazar! Click the sign, the sea, the palms and the resort to learn more.";
}
