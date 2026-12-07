// activities.cpp - Scene 5: Beach and Resort Activities (+ environmental message)   [Member 3]
#include "activities.h"
#include "beach.h"

// ------------------------------------------------------------ ball physics
static float ballY = 150.0f, ballVy = 0.0f, ballBoost = 0.0f, ballSpin = 0.0f;
static const float BALL_FLOOR = 74.0f, BALL_R = 20.0f;
static float ballX() { return 300.0f + 60.0f * sinf(app.time * 1.2f); }

void activitiesReset() { ballY = 150.0f; ballVy = 0.0f; ballBoost = 0.0f; }
void activitiesUpdate(float dt) {
    ballVy -= 1100.0f * dt;
    ballY  += ballVy * dt;
    if (ballY < BALL_FLOOR) { ballY = BALL_FLOOR; ballVy = 470.0f + ballBoost; ballBoost = 0.0f; }
    ballSpin += dt * 160.0f;
}

// ------------------------------------------------------------ keyframes for Rafi (collects the plastic)
static const int   NK = 10;
static const float KT[NK] = { 0, 2, 5, 5.6f, 9, 9.6f, 12, 12.6f, 15, 15.6f };
static const float KX[NK] = { 150, 150, 400, 400, 780, 780, 520, 520, 780, 780 };
static const float BIN_X = 835.0f, BIN_Y = 62.0f, BIN_S = 1.25f;
static const float RAFI_Y = 58.0f, RAFI_S = 1.10f;
static const float ITEM1_X = 400.0f, ITEM2_X = 520.0f;

static float rafiX(float t) {
    if (t <= KT[0]) return KX[0];
    for (int i = 0; i < NK - 1; ++i)
        if (t < KT[i + 1]) return lerpf(KX[i], KX[i + 1], (t - KT[i]) / (KT[i + 1] - KT[i]));
    return KX[NK - 1];
}

const char* activitiesCaption() {
    float t = app.sceneTime;
    if (t < 5.0f)  return "The family enjoys the beach: ball games, umbrellas and the resort. Click the ball!";
    if (t < 15.6f) return "Rafi notices plastic waste on the sand and carries it to the dustbin.";
    return "A clean beach keeps the sea, the birds and the fish healthy.";
}

// ------------------------------------------------------------ props
static void drawUmbrella(float x, float y, float s, const Color& a, const Color& b) {
    glPushMatrix(); glTranslatef(x, y, 0); glScalef(s, s, 1); glRotatef(-6, 0, 0, 1);
    setColor(0.85f, 0.85f, 0.88f); drawRect(-2, 0, 4, 125);
    for (int i = 0; i < 6; ++i) {
        if (i % 2) setColor(a); else setColor(b);
        drawArc(0, 120, 78, 180.0f - i * 30.0f - 30.0f, 180.0f - i * 30.0f, 8);
    }
    setColor(0.3f, 0.3f, 0.3f); drawCircle(0, 198, 4, 8);
    glPopMatrix();
}

static void drawChair(float x, float y, const Color& c) {
    setColor(0.55f, 0.55f, 0.58f); drawLine(x - 16, y, x - 14, y + 22, 3); drawLine(x + 18, y, x + 16, y + 22, 3);
    setColor(c);                   drawRect(x - 20, y + 22, 42, 5);
    setColor(shade(c, 0.8f));      drawQuad(x - 20, y + 27, x - 12, y + 27, x - 20, y + 62, x - 29, y + 62);
}

static void drawDustbin(float x, float y, float s, float lid) {
    glPushMatrix(); glTranslatef(x, y, 0); glScalef(s, s, 1);
    setColor(0.12f, 0.55f, 0.28f); drawQuad(-18, 0, 18, 0, 22, 50, -22, 50);
    setColor(0.08f, 0.42f, 0.20f); drawRect(-16, 10, 32, 3); drawRect(-18, 34, 36, 3);
    setColor(1, 1, 1);             drawTextCentered(0, 20, "BIN", GLUT_BITMAP_HELVETICA_12);
    glPushMatrix(); glTranslatef(-24, 50, 0); glRotatef(-lid, 0, 0, 1);   // opening lid (rotation about hinge)
    setColor(0.08f, 0.42f, 0.20f); drawRect(0, 0, 48, 6);
    glPopMatrix();
    glPopMatrix();
}

static void drawBottle(float x, float y, float ang) {
    glPushMatrix(); glTranslatef(x, y, 0); glRotatef(ang, 0, 0, 1);
    setColor(0.70f, 0.88f, 0.98f, 0.85f); drawRect(-5, -9, 10, 18); drawRect(-2.5f, 9, 5, 5);
    setColor(0.2f, 0.4f, 0.9f);           drawRect(-3, 14, 6, 3);
    setColor(0.1f, 0.3f, 0.7f);           drawRect(-5, -2, 10, 6);
    glPopMatrix();
}
static void drawBag(float x, float y) {
    setColor(1, 1, 1, 0.9f); drawEllipse(x, y, 12, 9, 12);
    setColor(0.8f, 0.8f, 0.85f); drawLine(x - 5, y + 7, x - 3, y + 14, 1.5f); drawLine(x + 5, y + 7, x + 3, y + 14, 1.5f);
}

static void drawBeachBall(float x, float y, float spin) {
    glPushMatrix(); glTranslatef(x, y, 0);
    float sq = clampf((y - BALL_FLOOR) / 25.0f, 0.0f, 1.0f);           // squash when touching sand
    glScalef(1.0f + 0.12f * (1 - sq), 0.88f + 0.12f * sq, 1);
    setColor(1, 1, 1); drawCircle(0, 0, BALL_R, 24);
    glRotatef(spin, 0, 0, 1);
    setColor(0.90f, 0.20f, 0.20f); drawArc(0, 0, BALL_R, 0, 60, 8);
    setColor(0.15f, 0.40f, 0.90f); drawArc(0, 0, BALL_R, 120, 180, 8);
    setColor(1.0f, 0.80f, 0.15f);  drawArc(0, 0, BALL_R, 240, 300, 8);
    glPopMatrix();
}

static void drawSandcastle(float x, float y) {
    setColor(0.88f, 0.74f, 0.45f); drawRect(x - 36, y, 72, 22);
    drawRect(x - 36, y + 22, 14, 8); drawRect(x - 12, y + 22, 14, 8); drawRect(x + 12, y + 22, 14, 8);
    drawTriangle(x - 18, y + 22, x + 18, y + 22, x, y + 52);
    setColor(0.95f, 0.2f, 0.2f); drawTriangle(x, y + 52, x, y + 64, x + 13, y + 58);
}

// item placement helper: ground -> hand -> dustbin
static bool itemPos(float t, float pickT, float dropT, float gx, float gy, float hx, float hy, float& ox, float& oy) {
    if (t < pickT)        { ox = gx; oy = gy; return true; }
    if (t < pickT + 0.6f) { float u = smooth01((t - pickT) / 0.6f); ox = lerpf(gx, hx, u); oy = lerpf(gy, hy, u); return true; }
    if (t < dropT)        { ox = hx; oy = hy; return true; }
    if (t < dropT + 0.6f) { float u = (t - dropT) / 0.6f; ox = lerpf(hx, BIN_X, u); oy = lerpf(hy, BIN_Y + 40, u * u); return true; }
    return false;
}

void activitiesDraw() {
    const float mix = skyMix();
    const float t = app.sceneTime;
    drawBeachBackdrop(mix);

    // resort, palms, sandcastle
    drawResort(15, 150, 0.95f, mix);
    drawPalmTree(965, 100, 1.1f);
    drawSandcastle(920, 58);

    // umbrella + chairs with mum and dad
    drawUmbrella(625, 98, 1.0f, rgb(0.92f, 0.22f, 0.25f), rgb(1, 1, 1));
    drawChair(585, 98, rgb(0.20f, 0.55f, 0.85f));
    drawChair(668, 98, rgb(0.95f, 0.65f, 0.15f));
    drawPerson(585, 98, 1.20f, lookDad(), 0.0f, true, true, 0.0f);
    drawPerson(668, 98, 1.10f, lookMom(), 0.0f, true, true, 0.0f);

    // two walking tourists in the background
    drawPerson(fmodf(40.0f * app.time + 300.0f, 1200.0f) - 100.0f, 135, 0.7f, lookTourist(0), app.time * 6.0f, true);
    drawPerson(1100.0f - fmodf(35.0f * app.time + 200.0f, 1200.0f), 128, 0.7f, lookTourist(1), app.time * 6.0f, false);

    // kids playing with the ball
    float bx = ballX();
    float armUp = 70.0f + 30.0f * sinf(app.time * 5.0f);
    drawPerson(215, 60, 0.85f, lookSister(), 0.0f, true, false, armUp);
    drawPerson(410, 66, 0.85f, lookTourist(1), 0.0f, false, false, armUp);
    drawBeachBall(bx, ballY, ballSpin);

    // plastic waste + dustbin
    float lid = 0.0f;
    float rx = rafiX(t);
    bool carrying = (t >= 5.0f && t < 9.6f) || (t >= 12.0f && t < 15.6f);
    if (fabsf(rx - 780.0f) < 6.0f && carrying) lid = 100.0f;
    if (t >= 9.0f && t < 10.2f) lid = 100.0f;
    if (t >= 15.0f && t < 16.2f) lid = 100.0f;
    drawDustbin(BIN_X, BIN_Y, BIN_S, lid);

    // Rafi
    bool facingRight = !(t >= 9.6f && t < 12.0f);
    bool moving = fabsf(rafiX(t + 0.05f) - rafiX(t - 0.05f)) > 0.001f && t > 0.0f;
    float arm = carrying ? 50.0f : 0.0f;
    if ((t >= 5.0f && t < 5.6f) || (t >= 12.0f && t < 12.6f)) arm = 50.0f;
    if (t >= 9.0f && t < 9.6f) arm = 50.0f;
    if (t >= 15.0f && t < 15.6f) arm = 50.0f;
    float hx, hy; personHandPos(rx, RAFI_Y, RAFI_S, facingRight, 50.0f, hx, hy);
    float ox, oy;
    drawPerson(rx, RAFI_Y, RAFI_S, lookRafi(), moving ? app.time * 9.0f : 0.0f, facingRight, false, arm);
    if (itemPos(t, 5.0f, 9.0f, ITEM1_X, 70, hx, hy, ox, oy)) drawBottle(ox, oy, t < 5.0f ? 80.0f : 10.0f);
    if (itemPos(t, 12.0f, 15.0f, ITEM2_X, 66, hx, hy, ox, oy)) drawBag(ox, oy);

    // happy message
    if (t > 15.8f) {
        float a = smooth01((t - 15.8f) / 0.7f);
        setColor(1, 1, 1, 0.92f * a); drawRect(300, 408, 400, 54);
        setColor(0.1f, 0.5f, 0.25f, a); drawRect(300, 408, 400, 4);
        drawTextCentered(500, 440, "Thank you, Rafi!", GLUT_BITMAP_HELVETICA_18);
        drawTextCentered(500, 419, "Always put plastic in a dustbin - keep our coast clean.", GLUT_BITMAP_HELVETICA_12);
        for (int i = 0; i < 6; ++i) {                      // sparkles above the bin
            float ph = fmodf(app.time * 0.9f + i / 6.0f, 1.0f);
            setColor(1.0f, 0.95f, 0.4f, a * (1.0f - ph));
            drawCircle(BIN_X - 30 + i * 12.0f, BIN_Y + 90 + ph * 40, 3.0f, 8);
        }
    }
}

bool activitiesClick(float wx, float wy, std::string& info) {
    float bx = ballX();
    float dx = wx - bx, dy = wy - ballY;
    if (dx * dx + dy * dy < 45.0f * 45.0f) {
        ballVy = 560.0f; ballBoost = 180.0f;               // kick the ball!
        info = "Boing! Playing ball games on the beach is a fun way to stay active.";
        return true;
    }
    float t = app.sceneTime;
    if (t < 9.6f && pointInRect(wx, wy, ITEM1_X - 20, 50, 40, 40) && t < 5.0f) { info = "Plastic waste harms sea turtles, fish and birds. Never leave it on the beach!"; return true; }
    if (t < 15.6f && pointInRect(wx, wy, ITEM2_X - 20, 50, 40, 40) && t < 12.0f) { info = "Plastic bags can drift into the sea and hurt marine life. Reduce, reuse, recycle."; return true; }
    if (pointInRect(wx, wy, BIN_X - 35, BIN_Y, 70, 90)) { info = "Dustbins keep the beach clean. Every visitor can help protect our coast."; return true; }
    if (pointInRect(wx, wy, 540, 98, 190, 160)) { info = "Umbrellas and chairs give shade, so families can relax by the sea."; return true; }
    if (pointInRect(wx, wy, 15, 150, 260, 220)) { info = "The resort gives tourists a place to stay and gives local people jobs."; return true; }
    return false;
}
