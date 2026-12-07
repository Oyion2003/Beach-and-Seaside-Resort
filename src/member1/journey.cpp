// journey.cpp - Scene 1: The Journey Begins (Dhaka -> bus -> road)   [Member 1]
#include "journey.h"
#include "beach.h"

static const float BUS_X = 330.0f, BUS_Y = 100.0f, BUS_W = 330.0f;
static const float DOOR_X = BUS_X + 266.0f;
static const float START_MOVE = 6.0f;          // bus begins to roll at this scene time
static float honkUntil = 0.0f;

// distance the scenery has scrolled (bus speeds up smoothly, then cruises)
static float scrollAt(float t) {
    const float v = 260.0f;
    if (t <= START_MOVE) return 0.0f;
    if (t <= START_MOVE + 3.0f) { float u = t - START_MOVE; return v * u * u / 6.0f; }
    return v * 1.5f + v * (t - START_MOVE - 3.0f);
}

// family members: position on the road before boarding
struct Boarder { float startX, delay, scale; };
static const Boarder BOARD[4] = { { 190, 0.8f, 1.10f }, { 140, 1.2f, 1.22f }, { 95, 1.6f, 1.12f }, { 50, 2.0f, 0.85f } };
static float boardP(int i, float t) { return clampf((t - BOARD[i].delay) / 3.2f, 0.0f, 1.0f); }

const char* journeyCaption() {
    if (app.sceneTime < 6.0f) return "Rafi and his family pack their bags and board the tourist bus in Dhaka.";
    return "The bus leaves Dhaka for Cox's Bazar - a long road trip across Bangladesh!";
}

static void drawTree(float x, float y, int variant) {
    setColor(0.40f, 0.26f, 0.12f); drawRect(x - 5, y, 10, 45);
    if (variant == 0) {
        setColor(0.15f, 0.55f, 0.20f); drawCircle(x, y + 62, 28); drawCircle(x - 20, y + 48, 20); drawCircle(x + 20, y + 48, 20);
        setColor(0.20f, 0.65f, 0.25f); drawCircle(x - 6, y + 70, 16);
    } else if (variant == 1) {
        setColor(0.12f, 0.50f, 0.18f); drawTriangle(x - 28, y + 30, x + 28, y + 30, x, y + 95);
        setColor(0.18f, 0.60f, 0.22f); drawTriangle(x - 22, y + 55, x + 22, y + 55, x, y + 105);
    } else {
        setColor(0.20f, 0.60f, 0.20f); drawCircle(x, y + 58, 24); drawCircle(x + 15, y + 70, 18); drawCircle(x - 16, y + 68, 17);
        setColor(0.95f, 0.45f, 0.2f); drawCircle(x + 6, y + 62, 3.5f, 8); drawCircle(x - 10, y + 72, 3.5f, 8);
    }
}

static void drawWheel(float cx, float cy, float angleDeg) {
    setColor(0.08f, 0.08f, 0.08f); drawCircle(cx, cy, 21, 28);
    setColor(0.65f, 0.65f, 0.68f); drawCircle(cx, cy, 12, 20);
    glPushMatrix();
    glTranslatef(cx, cy, 0);
    glRotatef(angleDeg, 0, 0, 1);                       // rotating wheel
    setColor(0.25f, 0.25f, 0.28f);
    for (int i = 0; i < 6; ++i) drawLine(0, 0, 11 * cosf(i * PI_F / 3), 11 * sinf(i * PI_F / 3), 2.5f);
    setColor(0.9f, 0.9f, 0.9f); drawCircle(0, 0, 3.0f, 10);
    glPopMatrix();
}

static void drawBus(float x, float y, float wheelAngle, float boardedMask[4], bool moving) {
    // body
    setColor(0.97f, 0.97f, 0.97f); drawRect(x, y, BUS_W, 90);
    setColor(0.84f, 0.12f, 0.20f); drawRect(x, y, BUS_W, 15);
    setColor(0.0f, 0.45f, 0.28f);  drawRect(x, y + 15, BUS_W, 10);
    setColor(0.55f, 0.57f, 0.60f); drawRect(x + 6, y + 90, BUS_W - 12, 7);
    setColor(0.45f, 0.47f, 0.5f);  drawRect(x + 30, y + 97, 150, 3);                 // roof rack rail
    setColor(0.0f, 0.45f, 0.28f);  drawText(x + 18, y + 30, "COX'S BAZAR EXPRESS", GLUT_BITMAP_HELVETICA_12);

    // windows (+ passengers)
    for (int i = 0; i < 5; ++i) {
        float wx = x + 14 + i * 48.0f, wy = y + 46;
        setColor(0.50f, 0.78f, 0.95f); drawRect(wx, wy, 38, 32);
        setColor(1, 1, 1, 0.35f); drawQuad(wx + 4, wy + 2, wx + 14, wy + 2, wx + 6, wy + 30, wx + 2, wy + 30);
        // window index 0..3 = sister, mom, dad, Rafi ; 4 = other passenger
        bool show = (i == 4) || boardedMask[i] > 0.5f;
        if (show) {
            float hr = (i == 0) ? 6.0f : 8.0f;
            Color hair = (i == 1) ? rgb(0.08f, 0.05f, 0.05f) : (i == 2 ? rgb(0.25f, 0.25f, 0.27f) : rgb(0.08f, 0.06f, 0.05f));
            setColor(0.30f + i * 0.1f, 0.35f, 0.65f - i * 0.08f); drawRect(wx + 19 - hr * 1.1f, wy, hr * 2.2f, hr * 1.3f);
            setColor(hair); drawCircle(wx + 18, wy + 10 + hr * 0.4f, hr + 0.8f, 16);
            setColor(0.80f, 0.57f, 0.40f); drawCircle(wx + 19, wy + 9 + hr * 0.4f, hr, 16);
            if (i == 3) {                                  // Rafi waves goodbye
                float wv = sinf(app.time * 7.0f);
                setColor(0.80f, 0.57f, 0.40f);
                drawLine(wx + 30, wy + 4, wx + 33 + 4 * wv, wy + 20, 4);
                drawCircle(wx + 33 + 4 * wv, wy + 22, 3.5f, 10);
            }
        }
    }
    // door + windshield
    setColor(0.50f, 0.78f, 0.95f); drawRect(x + 252, y + 28, 28, 50);
    setColor(0.1f, 0.3f, 0.2f);    drawLine(x + 266, y + 28, x + 266, y + 78, 2);
    drawRect(x + 252, y + 53, 28, 1.5f);
    setColor(0.40f, 0.70f, 0.90f); drawQuad(x + 290, y + 30, x + 328, y + 30, x + 324, y + 82, x + 290, y + 82);
    setColor(1, 1, 1, 0.3f);       drawQuad(x + 296, y + 32, x + 306, y + 32, x + 300, y + 80, x + 294, y + 80);
    // lights, bumper
    setColor(1.0f, 0.95f, 0.5f);   drawCircle(x + BUS_W - 6, y + 28, 7, 14);
    setColor(1.0f, 0.95f, 0.5f, 0.25f); drawCircle(x + BUS_W - 6, y + 28, 14, 16);
    setColor(0.9f, 0.1f, 0.1f);    drawRect(x, y + 20, 4, 10);
    setColor(0.35f, 0.35f, 0.38f); drawRect(x + BUS_W - 6, y + 2, 10, 10); drawRect(x - 3, y + 2, 8, 10);
    // wheels
    drawWheel(x + 70, y + 2, wheelAngle);
    drawWheel(x + 250, y + 2, wheelAngle);
    (void)moving;
}

void journeyDraw() {
    const float mix = skyMix();
    const float t = app.sceneTime;
    const float sc = scrollAt(t);
    const bool  moving = t > START_MOVE;

    drawSkyBackground(mix); drawSun(mix); drawClouds(mix); drawBirds();

    // Dhaka skyline at the very beginning (far parallax)
    for (int i = 0; i < 9; ++i) {
        float bx = 10.0f + i * 38.0f - sc * 0.2f, bh = 40.0f + (i * 37 % 55);
        setColor(0.52f, 0.58f, 0.70f); drawRect(bx, 250, 30, bh);
        setColor(0.85f, 0.92f, 1.0f, 0.8f);
        for (int r = 0; r < 4; ++r) drawRect(bx + 6, 258 + r * 14.0f, 6, 6), drawRect(bx + 18, 258 + r * 14.0f, 6, 6);
    }
    // hills (parallax)
    setColor(0.40f, 0.70f, 0.50f);
    glBegin(GL_QUAD_STRIP);
    for (int xx = 0; xx <= WORLD_W; xx += 10) {
        float u = xx + sc * 0.15f;
        float yy = 275.0f + 26.0f * sinf(u * 0.012f) + 12.0f * sinf(u * 0.031f);
        glVertex2f((float)xx, yy); glVertex2f((float)xx, 200.0f);
    }
    glEnd();
    // fields, road, grass
    setColor(0.52f, 0.78f, 0.30f); drawRect(0, 140, WORLD_W, 110);
    setColor(0.60f, 0.84f, 0.36f);
    for (int r = 0; r < 4; ++r) drawRect(0, 150 + r * 25.0f, WORLD_W, 8);
    // trees (mid parallax)
    float toff = fmodf(sc * 0.6f, 170.0f);
    int   tbase = (int)floorf(sc * 0.6f / 170.0f);
    for (int i = -1; i < 7; ++i) drawTree(i * 170.0f - toff + 40.0f, 195.0f, (((tbase + i) % 3) + 3) % 3);
    // house at the start (Rafi's home)
    float hx = 30.0f - sc * 0.8f;
    if (hx > -200) {
        setColor(0.93f, 0.85f, 0.65f); drawRect(hx, 175, 120, 70);
        setColor(0.70f, 0.30f, 0.20f); drawTriangle(hx - 12, 245, hx + 132, 245, hx + 60, 295);
        setColor(0.45f, 0.30f, 0.15f); drawRect(hx + 15, 175, 28, 45);
        setColor(0.55f, 0.80f, 0.95f); drawRect(hx + 70, 195, 34, 30);
    }
    // road
    setColor(0.27f, 0.27f, 0.30f); drawRect(0, 60, WORLD_W, 120);
    setColor(0.95f, 0.95f, 0.95f); drawRect(0, 176, WORLD_W, 4); drawRect(0, 60, WORLD_W, 3);
    float doff = fmodf(sc, 100.0f);
    setColor(1.0f, 0.92f, 0.3f);
    for (float dx = -doff; dx < WORLD_W; dx += 100.0f) drawRect(dx, 117, 60, 6);
    setColor(0.35f, 0.65f, 0.25f); drawRect(0, 0, WORLD_W, 60);
    setColor(0.28f, 0.55f, 0.20f);
    for (int i = 0; i < 14; ++i) drawTriangle(i * 80.0f - fmodf(sc * 1.2f, 80.0f), 0, i * 80.0f - fmodf(sc * 1.2f, 80.0f) + 10, 22, i * 80.0f - fmodf(sc * 1.2f, 80.0f) + 20, 0);

    // road sign (scrolls with the road)
    float sx = 1100.0f - fmodf(sc, 1500.0f);
    setColor(0.4f, 0.4f, 0.42f); drawRect(sx + 20, 180, 5, 70); drawRect(sx + 160, 180, 5, 70);
    setColor(0.0f, 0.50f, 0.30f); drawRect(sx, 238, 185, 44);
    setColor(1, 1, 1);            drawRect(sx + 3, 241, 179, 1.5f); drawRect(sx + 3, 278, 179, 1.5f);
    drawTextCentered(sx + 92, 262, "COX'S BAZAR >>", GLUT_BITMAP_HELVETICA_18);
    drawTextCentered(sx + 92, 247, "south-east", GLUT_BITMAP_HELVETICA_12);

    // boarding status
    float boarded[4];
    for (int i = 0; i < 4; ++i) boarded[i] = (boardP(i, t) >= 1.0f) ? 1.0f : 0.0f;
    // window 0 = sister, 1 = mom, 2 = dad, 3 = Rafi (see drawBus)
    float mask[4] = { boarded[3], boarded[2], boarded[1], boarded[0] };

    // exhaust puffs
    if (moving) {
        for (int i = 0; i < 6; ++i) {
            float ph = fmodf(app.time * 0.9f + i / 6.0f, 1.0f);
            setColor(0.6f, 0.6f, 0.62f, 0.38f * (1.0f - ph));
            drawCircle(BUS_X - 8 - ph * 70, BUS_Y + 10 + ph * 28, 4 + ph * 11, 14);
        }
    }

    // the bus (bounces slightly while moving)
    float bob = moving ? sinf(app.time * 14.0f) * 1.2f : 0.0f;
    float wheelAngle = -sc / 21.0f * 180.0f / PI_F;
    glPushMatrix(); glTranslatef(0, bob, 0);
    drawBus(BUS_X, BUS_Y, wheelAngle, mask, moving);
    glPopMatrix();

    // family walking to the bus door
    PersonLook looks[4] = { lookRafi(), lookDad(), lookMom(), lookSister() };
    for (int i = 0; i < 4; ++i) {
        float p = boardP(i, t);
        if (p >= 1.0f) continue;
        float x = lerpf(BOARD[i].startX, DOOR_X, p);
        float walk = (p > 0.0f) ? app.time * 9.0f + i : 0.0f;
        float arm = 0.0f;
        if (i == 1) arm = 8.0f;                              // dad carries a suitcase
        drawPerson(x, 70, BOARD[i].scale, looks[i], walk, true, false, arm);
        if (i == 1) {
            float hx, hy; personHandPos(x, 70, BOARD[i].scale, true, 8.0f, hx, hy);
            setColor(0.50f, 0.28f, 0.12f); drawRect(hx - 9, hy - 26, 20, 24);
            setColor(0.30f, 0.15f, 0.06f); drawRect(hx - 4, hy - 2, 10, 3);
        }
    }

    // honk bubble
    if (app.time < honkUntil) {
        setColor(1, 1, 1, 0.95f); drawEllipse(BUS_X + 290, BUS_Y + 150, 62, 22, 24);
        drawTriangle(BUS_X + 270, BUS_Y + 132, BUS_X + 285, BUS_Y + 132, BUS_X + 285, BUS_Y + 112);
        setColor(0.8f, 0.1f, 0.1f); drawTextCentered(BUS_X + 290, BUS_Y + 145, "BEEP BEEP!", GLUT_BITMAP_HELVETICA_18);
    }
}

bool journeyClick(float wx, float wy, std::string& info) {
    float sc = scrollAt(app.sceneTime);
    float sx = 1100.0f - fmodf(sc, 1500.0f);
    if (pointInRect(wx, wy, BUS_X, 80, BUS_W, 120)) {
        honkUntil = app.time + 1.6f;
        info = "Tourist buses connect Dhaka with Cox's Bazar. The trip is roughly 400 km and takes many hours by road.";
        return true;
    }
    if (pointInRect(wx, wy, sx, 180, 185, 105)) {
        info = "Road signs guide travellers from Dhaka south-east towards Cox's Bazar.";
        return true;
    }
    if (app.sceneTime < 5.5f && pointInRect(wx, wy, 30, 60, 560, 130)) {
        info = "Rafi is a university student. He is travelling with his parents and his little sister.";
        return true;
    }
    return false;
}
