// fishing.cpp - Scene 3: Local Life and Fishing Culture   [Member 2]
#include "fishing.h"
#include "beach.h"

// ------------------------------------------------------------ wooden fishing boat
void drawBoat(float x, float y, float s, bool right, const Color& hull, const Color& sail, float t) {
    float bob = sinf(t * 1.6f) * 3.0f * s;
    float rot = sinf(t * 1.3f + 1.0f) * 3.0f;
    glPushMatrix();
    glTranslatef(x, y + bob, 0);
    glRotatef(rot, 0, 0, 1);
    glScalef(right ? s : -s, s, 1);

    setColor(hull);                  drawQuad(-62, 0, 62, 0, 95, 30, -82, 24);
    setColor(shade(hull, 0.65f));    drawQuad(-62, 0, 62, 0, 72, 10, -68, 9);
    setColor(shade(hull, 1.35f));    drawQuad(-82, 24, 95, 30, 95, 35, -82, 29);
    setColor(0.95f, 0.95f, 0.95f);   drawCircle(70, 20, 3.5f, 10);                       // painted eye
    // fisherman in the boat
    setColor(0.9f, 0.9f, 0.85f);     drawRect(44, 28, 12, 16);
    setColor(0.80f, 0.57f, 0.40f);   drawCircle(50, 50, 6, 12);
    setColor(0.90f, 0.78f, 0.38f);   drawTriangle(41, 54, 59, 54, 50, 66);
    // bamboo canopy
    setColor(0.55f, 0.40f, 0.20f);   drawRect(-36, 26, 48, 18);
    setColor(0.35f, 0.25f, 0.12f);   drawTriangle(-42, 44, 18, 44, -12, 62);
    // mast and sail
    setColor(0.30f, 0.20f, 0.10f);   drawRect(26, 28, 4, 66);
    setColor(sail);                  drawTriangle(30, 92, 30, 40, -12, 42); drawTriangle(30, 92, 30, 40, 78, 44);
    setColor(0.9f, 0.1f, 0.15f);     drawTriangle(30, 94, 30, 106, 44, 100);               // pennant
    glPopMatrix();
}

// ------------------------------------------------------------ boat paths
struct BoatDef { float x0, y, s, v; bool right; };
static const BoatDef BD[3] = { { 80, 292, 0.62f, 24, true }, { 650, 262, 0.85f, 30, false }, { 470, 218, 1.10f, 0, false } };
static const Color HULL[3] = { { 0.80f, 0.20f, 0.15f }, { 0.15f, 0.40f, 0.70f }, { 0.12f, 0.55f, 0.35f } };
static const Color SAIL[3] = { { 0.97f, 0.92f, 0.78f }, { 0.97f, 0.62f, 0.20f }, { 0.98f, 0.85f, 0.30f } };

static void boatPos(int i, float& x, float& y) {
    y = BD[i].y;
    if (BD[i].v == 0.0f) { x = BD[i].x0; return; }
    float d = fmodf(BD[i].x0 + BD[i].v * app.time, 1300.0f);
    x = BD[i].right ? d - 150.0f : 1150.0f - d;
}

static void drawRope(float x1, float y1, float x2, float y2, float sag) {
    glLineWidth(2.5f); setColor(0.80f, 0.68f, 0.46f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 20; ++i) {
        float u = i / 20.0f;
        glVertex2f(lerpf(x1, x2, u), lerpf(y1, y2, u) - sag * 4.0f * u * (1.0f - u));
    }
    glEnd();
}

static void drawFish(float x, float y, float angle, float s) {
    glPushMatrix(); glTranslatef(x, y, 0); glRotatef(angle, 0, 0, 1); glScalef(s, s, 1);
    setColor(0.75f, 0.82f, 0.88f); drawEllipse(0, 0, 14, 6, 16);
    setColor(0.55f, 0.65f, 0.75f); drawTriangle(-12, 0, -22, 7, -22, -7);
    setColor(0.1f, 0.1f, 0.1f);    drawCircle(8, 1.5f, 1.3f, 6);
    glPopMatrix();
}

void fishingDraw() {
    const float mix = skyMix();
    drawBeachBackdrop(mix);
    drawPalmTree(40, 95, 1.2f);
    drawPalmTree(965, 105, 1.1f);

    // moving boats
    for (int i = 0; i < 3; ++i) {
        float bx, by; boatPos(i, bx, by);
        drawBoat(bx, by, BD[i].s, BD[i].right, HULL[i], SAIL[i], app.time + i * 2.0f);
    }
    // jumping fish
    {
        float ph = fmodf(app.time, 5.0f) / 1.1f;
        if (ph < 1.0f) {
            float fx = 150.0f + 90.0f * ph, fy = 262.0f + 60.0f * 4.0f * ph * (1.0f - ph);
            float ang = atan2f(60.0f * 4.0f * (1.0f - 2.0f * ph), 90.0f) * 180.0f / PI_F;
            drawFish(fx, fy, ang, 1.0f);
        }
    }

    // two fishermen pulling a rope attached to the boat near the shore
    float bowX, bowY; boatPos(2, bowX, bowY);
    bowX -= 95.0f * BD[2].s; bowY += 30.0f * BD[2].s;
    float f1x = 190.0f + 8.0f * sinf(app.time * 1.5f), f2x = 262.0f + 8.0f * sinf(app.time * 1.5f + 0.6f);
    float h1x, h1y, h2x, h2y;
    personHandPos(f1x, 95, 1.15f, true, 70, h1x, h1y);
    personHandPos(f2x, 82, 1.10f, true, 70, h2x, h2y);
    drawRope(h1x, h1y, bowX, bowY, 26);
    drawRope(h2x, h2y, bowX, bowY, 18);
    drawPerson(f1x, 95, 1.15f, lookFisher(0), app.time * 3.0f, true, false, 70);
    drawPerson(f2x, 82, 1.10f, lookFisher(1), app.time * 3.0f + 1.0f, true, false, 70);

    // Rafi listens to the fishermen
    drawPerson(345, 62, 1.10f, lookRafi(), 0.0f, false, false, 40.0f + 10.0f * sinf(app.time * 2.0f));

    // drying net between two poles
    setColor(0.40f, 0.27f, 0.13f); drawRect(688, 90, 7, 160); drawRect(878, 90, 7, 160);
    glLineWidth(1.2f); setColor(0.92f, 0.88f, 0.72f, 0.95f);
    for (int j = 0; j <= 16; ++j) {
        float u = j / 16.0f, xx = lerpf(691, 881, u);
        float sw = 2.0f * sinf(app.time * 1.5f + u * 4.0f);
        float yt = 242 - 18 * sinf(PI_F * u), yb = 150 - 10 * sinf(PI_F * u) + sw;
        drawLine(xx, yt, xx, yb, 1.2f);
    }
    for (int k = 0; k <= 5; ++k) {
        float v = k / 5.0f;
        glBegin(GL_LINE_STRIP);
        for (int j = 0; j <= 16; ++j) {
            float u = j / 16.0f, xx = lerpf(691, 881, u);
            float yt = 242 - 18 * sinf(PI_F * u), yb = 150 - 10 * sinf(PI_F * u) + 2.0f * sinf(app.time * 1.5f + u * 4.0f);
            glVertex2f(xx, lerpf(yb, yt, v));
        }
        glEnd();
    }
    for (int j = 0; j <= 16; j += 2) {                                   // orange floats
        float u = j / 16.0f;
        setColor(0.95f, 0.45f, 0.1f); drawCircle(lerpf(691, 881, u), 242 - 18 * sinf(PI_F * u), 4, 10);
    }

    // third fisherman mends the net, basket of fish next to him
    drawPerson(765, 70, 1.2f, lookFisher(2), 0.0f, true, false, 80.0f + 25.0f * sinf(app.time * 4.0f));
    setColor(0.72f, 0.52f, 0.25f); drawEllipse(630, 62, 44, 20, 24); drawRect(586, 62, 88, 26);
    setColor(0.55f, 0.38f, 0.16f); drawRect(586, 76, 88, 4); drawRect(586, 66, 88, 3);
    drawFish(610, 92, 25, 1.0f); drawFish(640, 96, 160, 1.0f); drawFish(660, 90, 60, 0.9f);
    setColor(0.72f, 0.52f, 0.25f); drawEllipse(630, 88, 44, 9, 24);

    // splash rings around the anchored boat
    for (int i = 0; i < 3; ++i) {
        float ph = fmodf(app.time * 0.5f + i / 3.0f, 1.0f);
        setColor(1, 1, 1, 0.5f * (1.0f - ph)); glLineWidth(2.0f);
        glBegin(GL_LINE_LOOP);
        for (int k = 0; k < 36; ++k) { float a = k * PI_F / 18.0f; glVertex2f(470 + cosf(a) * (60 + 70 * ph), 213 + sinf(a) * (8 + 8 * ph)); }
        glEnd();
    }
}

const char* fishingCaption() { return "Rafi meets the fishermen. Their wooden boats, nets and the sea are their livelihood."; }

bool fishingClick(float wx, float wy, std::string& info) {
    if (pointInRect(wx, wy, 150, 70, 170, 160) || pointInRect(wx, wy, 725, 60, 80, 150)) {
        info = "Thousands of families on Bangladesh's coast depend on fishing for their livelihood.";
        return true;
    }
    for (int i = 0; i < 3; ++i) {
        float bx, by; boatPos(i, bx, by);
        if (pointInRect(wx, wy, bx - 90 * BD[i].s, by - 5, 185 * BD[i].s, 110 * BD[i].s)) {
            info = "Traditional wooden boats with simple sails are used to fish in the Bay of Bengal.";
            return true;
        }
    }
    if (pointInRect(wx, wy, 686, 145, 200, 110)) {
        info = "Fishermen dry and mend their nets on the beach by hand after each trip.";
        return true;
    }
    if (pointInRect(wx, wy, 580, 50, 100, 60)) {
        info = "The day's catch is sold fresh at local markets and food stalls.";
        return true;
    }
    return false;
}
