// food.cpp - Scene 4: Taste of Bangladesh (food stall, grill smoke, family meal)   [Member 3]
#include "food.h"
#include "beach.h"

static void drawCoconut(float x, float y, float r) {
    setColor(0.46f, 0.66f, 0.26f); drawCircle(x, y, r, 18);
    setColor(0.38f, 0.56f, 0.20f); drawArc(x, y, r * 0.8f, 200, 340, 8);
    setColor(0.95f, 0.30f, 0.30f); drawLine(x + 2, y + r * 0.6f, x + 8, y + r + 14, 3);   // straw
    setColor(1, 1, 1);             drawLine(x + 5, y + r * 0.8f, x + 11, y + r + 14, 2);
}

static void drawGrilledFish(float x, float y, float angle) {
    glPushMatrix(); glTranslatef(x, y, 0); glRotatef(angle, 0, 0, 1);
    setColor(0.62f, 0.38f, 0.18f); drawEllipse(0, 0, 20, 7.5f, 16);
    setColor(0.48f, 0.28f, 0.12f); drawTriangle(-18, 0, -30, 9, -30, -9);
    setColor(0.25f, 0.13f, 0.06f); drawLine(-8, 5, -8, -5, 1.5f); drawLine(0, 6, 0, -6, 1.5f); drawLine(8, 5, 8, -5, 1.5f);
    setColor(1, 1, 1);             drawCircle(13, 2, 1.8f, 6);
    glPopMatrix();
}

void foodDraw() {
    const float mix = skyMix();
    const float t = app.time;
    drawBeachBackdrop(mix);
    drawPalmTree(925, 100, 1.2f);
    drawPalmTree(30, 100, 1.1f);

    // ---- stall ----
    setColor(0.72f, 0.52f, 0.30f); drawRect(550, 105, 300, 120);                       // back wall
    setColor(0.60f, 0.42f, 0.22f);
    for (int i = 0; i < 8; ++i) drawRect(550 + i * 38.0f, 105, 2, 120);
    setColor(0.45f, 0.28f, 0.12f); drawRect(543, 105, 9, 175); drawRect(848, 105, 9, 175);   // posts
    // hanging dried fish & lantern on the wall
    setColor(0.8f, 0.8f, 0.82f);   for (int i = 0; i < 3; ++i) drawEllipse(580 + i * 22.0f, 200, 5, 14, 10);
    drawLine(570, 220, 650, 220, 2);

    // vendor (behind the counter, facing left towards customers)
    drawPerson(675, 128, 1.18f, lookVendor(), 0.0f, false, false, 55.0f + 18.0f * sinf(t * 3.0f));

    // counter
    setColor(0.55f, 0.35f, 0.18f); drawRect(548, 105, 304, 62);
    setColor(0.45f, 0.28f, 0.12f); drawRect(541, 165, 318, 11);
    setColor(0.65f, 0.43f, 0.22f); for (int i = 0; i < 6; ++i) drawRect(556 + i * 50.0f, 112, 40, 48);
    // food on counter
    setColor(1, 1, 1); drawEllipse(600, 180, 26, 5, 20);
    drawGrilledFish(600, 187, 5); 
    setColor(1, 1, 1); drawEllipse(668, 180, 26, 5, 20);
    setColor(0.95f, 0.55f, 0.25f); for (int i = 0; i < 5; ++i) drawCircle(655 + i * 7.0f, 187 + (i % 2) * 3.0f, 5, 10);   // prawns
    drawCoconut(775, 190, 14); drawCoconut(802, 187, 14); drawCoconut(789, 210, 14);

    // awning
    for (int i = 0; i < 10; ++i) {
        float x0 = 530 + i * 34.0f;
        if (i % 2) setColor(0.90f, 0.20f, 0.20f); else setColor(1, 1, 1);
        drawQuad(545 + i * 31.0f, 305, 545 + (i + 1) * 31.0f, 305, x0 + 34, 268, x0, 268);
        drawArc(x0 + 17, 268, 17, 180, 360, 10);
    }
    // signboard
    setColor(0.07f, 0.33f, 0.22f); drawRect(590, 310, 230, 44);
    setColor(1.0f, 0.85f, 0.3f);   drawRect(594, 314, 222, 2); drawRect(594, 348, 222, 2);
    setColor(1, 1, 1);
    drawTextCentered(705, 326, "GRILLED FISH & COCONUT", GLUT_BITMAP_HELVETICA_12);

    // ---- grill with animated smoke ----
    setColor(0.30f, 0.30f, 0.32f); drawRect(458, 105, 5, 42); drawRect(534, 105, 5, 42);
    setColor(0.22f, 0.22f, 0.25f); drawRect(450, 142, 97, 28);
    float glow = 0.75f + 0.25f * sinf(t * 9.0f);
    setColor(1.0f, 0.45f * glow, 0.05f); drawRect(456, 160, 85, 7);
    for (int i = 0; i < 4; ++i) { setColor(1.0f, 0.7f, 0.1f, 0.5f * glow); drawCircle(466 + i * 22.0f, 168 + 4 * sinf(t * 10 + i), 5, 8); }
    drawGrilledFish(480, 176, 4); drawGrilledFish(520, 176, -4);
    setColor(0.4f, 0.4f, 0.42f); drawLine(452, 174, 545, 174, 2.5f);
    for (int i = 0; i < 9; ++i) {                                        // rising smoke
        float ph = fmodf(t * 0.45f + i / 9.0f, 1.0f);
        float sx = 500 + sinf(ph * 7.0f + i) * 16.0f + ph * 18.0f, sy = 185 + ph * 150.0f;
        setColor(0.72f, 0.72f, 0.75f, 0.55f * (1.0f - ph)); drawCircle(sx, sy, 7 + ph * 20, 16);
    }

    // ---- the family's table ----
    PersonLook looks[4] = { lookSister(), lookRafi(), lookMom(), lookDad() };
    float sc[4] = { 0.85f, 1.10f, 1.12f, 1.22f }, px[4] = { 165, 235, 305, 375 };
    for (int i = 0; i < 4; ++i) {
        float eat = fmaxf(0.0f, sinf(t * 1.6f + i * 1.3f));
        drawPerson(px[i], 62, sc[i], looks[i], 0.0f, (i % 2) == 0, false, lerpf(20.0f, 125.0f, eat));
    }
    setColor(0.9f, 0.9f, 0.9f); drawRect(128, 48, 274, 50);
    for (int r = 0; r < 3; ++r) for (int c = 0; c < 22; ++c)
        if ((r + c) % 2 == 0) { setColor(0.85f, 0.25f, 0.25f); drawRect(128 + c * 12.4f, 48 + r * 16.7f, 12.4f, 16.7f); }
    setColor(0.55f, 0.36f, 0.18f); drawRect(120, 96, 290, 9);
    setColor(1, 1, 1);
    for (int i = 0; i < 4; ++i) drawEllipse(px[i] + 30, 108, 22, 4.5f, 16);
    drawGrilledFish(200, 114, 5); drawGrilledFish(345, 114, -5);
    drawCoconut(285, 118, 12); drawCoconut(405 - 15, 118, 12);
    for (int i = 0; i < 3; ++i) {                                         // steam from the plates
        float ph = fmodf(t * 0.6f + i * 0.33f, 1.0f);
        setColor(1, 1, 1, 0.4f * (1.0f - ph)); drawCircle(210 + i * 6.0f + sinf(ph * 6 + i) * 4, 125 + ph * 30, 4 + ph * 4, 10);
    }
}

const char* foodCaption() { return "The family tastes Bangladesh: grilled fish, fresh seafood and cool coconut water."; }

bool foodClick(float wx, float wy, std::string& info) {
    if (pointInRect(wx, wy, 770, 170, 70, 55)) { info = "Coconut water is a refreshing natural drink, perfect on a hot beach day."; return true; }
    if (pointInRect(wx, wy, 625, 105, 100, 130)) { info = "Local vendors prepare food fresh. Many stalls are small family businesses."; return true; }
    if (pointInRect(wx, wy, 585, 305, 240, 55)) { info = "Seafood is a favourite of visitors to Cox's Bazar: fish, prawns and more."; return true; }
    if (pointInRect(wx, wy, 440, 105, 115, 200)) { info = "Fresh fish is grilled over hot coals. The smoky smell fills the beach!"; return true; }
    if (pointInRect(wx, wy, 120, 47, 290, 130)) { info = "Sharing a meal together is an important part of a family holiday."; return true; }
    return false;
}
