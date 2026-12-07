// beach.cpp - sky, sun, clouds, birds, sea, sand, palm trees, resort and flag   [Member 2]
#include "beach.h"

float sunX(float mix) { return lerpf(790.0f, 520.0f, mix); }
float sunY(float mix) { return lerpf(470.0f, HORIZON_Y - 10.0f, mix); }

float shoreY(float x) {
    return SHORE_Y + 7.0f * sinf(x * 0.02f + app.time * 1.2f) + 3.0f * sinf(x * 0.05f - app.time * 0.9f);
}

// ------------------------------------------------------------ sky
void drawSkyBackground(float mix) {
    Color topDay = rgb(0.20f, 0.55f, 0.95f), botDay = rgb(0.72f, 0.90f, 1.00f);
    Color topSet = rgb(0.12f, 0.08f, 0.32f), botSet = rgb(1.00f, 0.60f, 0.25f);
    Color top = mixColor(topDay, topSet, mix), bot = mixColor(botDay, botSet, mix);
    setColor(bot);
    drawRect(0, 0, WORLD_W, HORIZON_Y);
    drawRectGradient(0, HORIZON_Y, WORLD_W, WORLD_H - HORIZON_Y, bot, top);
}

void drawSun(float mix) {
    float sx = sunX(mix), sy = sunY(mix);
    float r  = lerpf(40.0f, 56.0f, mix);
    Color c  = mixColor(rgb(1.0f, 0.93f, 0.25f), rgb(1.0f, 0.40f, 0.08f), mix);
    for (int i = 4; i >= 1; --i) { setColor(c, 0.10f); drawCircle(sx, sy, r * (1.0f + 0.45f * i), 48); }
    if (mix < 0.7f) {                                  // rotating rays in daytime
        setColor(1.0f, 0.92f, 0.3f, 0.8f * (1.0f - mix / 0.7f));
        for (int k = 0; k < 12; ++k) {
            float a = app.time * 0.3f + k * PI_F / 6.0f;
            drawLine(sx + cosf(a) * r * 1.25f, sy + sinf(a) * r * 1.25f,
                     sx + cosf(a) * r * 1.6f,  sy + sinf(a) * r * 1.6f, 3.0f);
        }
    }
    setColor(c); drawCircle(sx, sy, r, 48);
}

void drawCloud(float x, float y, float s, const Color& c) {
    setColor(c, 0.93f);
    drawCircle(x, y, 24 * s); drawCircle(x + 28 * s, y + 8 * s, 30 * s); drawCircle(x - 28 * s, y - 2 * s, 20 * s);
    drawCircle(x + 58 * s, y - 3 * s, 21 * s); drawEllipse(x + 15 * s, y - 14 * s, 62 * s, 14 * s);
}

void drawClouds(float mix) {
    static const float cx[4] = { 100, 420, 700, 900 }, cy[4] = { 500, 545, 480, 525 };
    static const float cs[4] = { 1.0f, 0.8f, 1.2f, 0.7f }, cv[4] = { 12, 8, 10, 14 };
    Color col = mixColor(rgb(1, 1, 1), rgb(1.0f, 0.74f, 0.65f), mix);
    for (int i = 0; i < 4; ++i)
        drawCloud(fmodf(cx[i] + cv[i] * app.time, 1300.0f) - 150.0f, cy[i], cs[i], col);
}

void drawBirds() {
    static const float bx[5] = { 80, 260, 430, 620, 850 }, by[5] = { 470, 520, 430, 500, 455 };
    static const float sp[5] = { 26, 20, 32, 24, 28 };
    for (int i = 0; i < 5; ++i) {
        float x = fmodf(bx[i] + sp[i] * app.time, 1200.0f) - 100.0f;
        float y = by[i] + 12.0f * sinf(app.time * 0.7f + i * 1.3f);
        float f = sinf(app.time * 7.0f + i * 2.0f) * 7.0f;           // wing flap
        glLineWidth(2.5f);
        setColor(0.12f, 0.12f, 0.16f, 0.9f);
        glBegin(GL_LINE_STRIP);
        glVertex2f(x - 14, y + f); glVertex2f(x - 6, y + f * 0.4f + 3); glVertex2f(x, y);
        glVertex2f(x + 6, y + f * 0.4f + 3); glVertex2f(x + 14, y + f);
        glEnd();
    }
}

// ------------------------------------------------------------ sea + sand
void drawSea(float mix) {
    Color farC  = mixColor(rgb(0.50f, 0.80f, 0.92f), rgb(0.95f, 0.55f, 0.35f), mix);
    Color nearC = mixColor(rgb(0.08f, 0.48f, 0.74f), rgb(0.28f, 0.16f, 0.38f), mix);
    float y0 = SHORE_Y - 40.0f;
    drawRectGradient(0, y0, WORLD_W, HORIZON_Y - y0, nearC, farC);

    // sun glitter / reflection
    float sx = sunX(mix);
    for (int i = 0; i < 10; ++i) {
        float yy = HORIZON_Y - 5.0f - i * 13.0f;
        float hw = 10.0f + i * 7.0f + 4.0f * sinf(app.time * 2.0f + i);
        float a  = (0.18f + 0.45f * mix) * (1.0f - i / 12.0f);
        setColor(1.0f, 0.85f, 0.45f, a);
        drawRect(sx - hw + 5.0f * sinf(app.time * 1.3f + i * 1.7f), yy, hw * 2.0f, 4.0f);
    }

    // moving wave lines
    glLineWidth(2.0f);
    for (int k = 0; k < 6; ++k) {
        float base = HORIZON_Y - 18.0f - k * 22.0f, amp = 1.5f + k * 0.7f;
        setColor(1, 1, 1, 0.30f);
        glBegin(GL_LINES);
        for (int xx = 0; xx < WORLD_W; xx += 8) {
            if (sinf(xx * 0.02f + k * 2.3f) < -0.1f) continue;
            float y1 = base + amp * sinf(xx * 0.035f + app.time * 1.6f + k * 1.9f);
            float y2 = base + amp * sinf((xx + 8) * 0.035f + app.time * 1.6f + k * 1.9f);
            glVertex2f((float)xx, y1); glVertex2f((float)(xx + 8), y2);
        }
        glEnd();
    }
}

void drawSand(float mix) {
    Color topC = mixColor(rgb(0.95f, 0.86f, 0.62f), rgb(0.86f, 0.62f, 0.52f), mix);
    Color botC = mixColor(rgb(0.86f, 0.72f, 0.46f), rgb(0.50f, 0.36f, 0.40f), mix);
    glBegin(GL_QUAD_STRIP);
    for (int xx = 0; xx <= WORLD_W; xx += 20) {
        setColor(topC); glVertex2f((float)xx, shoreY((float)xx));
        setColor(botC); glVertex2f((float)xx, 0.0f);
    }
    glEnd();
    glBegin(GL_QUAD_STRIP);                                    // wet sand band
    for (int xx = 0; xx <= WORLD_W; xx += 20) {
        float yy = shoreY((float)xx);
        setColor(0.45f, 0.35f, 0.25f, 0.35f); glVertex2f((float)xx, yy);
        setColor(0.45f, 0.35f, 0.25f, 0.0f);  glVertex2f((float)xx, yy - 16.0f);
    }
    glEnd();
    glLineWidth(3.0f); setColor(1, 1, 1, 0.9f);                // foam
    glBegin(GL_LINE_STRIP);
    for (int xx = 0; xx <= WORLD_W; xx += 10) glVertex2f((float)xx, shoreY((float)xx) + 2.0f);
    glEnd();
    glLineWidth(2.0f); setColor(1, 1, 1, 0.4f);
    glBegin(GL_LINE_STRIP);
    for (int xx = 0; xx <= WORLD_W; xx += 10) glVertex2f((float)xx, shoreY((float)xx) + 8.0f + 2.0f * sinf(xx * 0.06f + app.time * 2.0f));
    glEnd();
}

void drawBeachBackdrop(float mix) {
    drawSkyBackground(mix);
    drawSun(mix);
    drawClouds(mix);
    drawBirds();
    drawSea(mix);
    drawSand(mix);
}

// ------------------------------------------------------------ palm tree (swaying)
void drawPalmTree(float x, float y, float s) {
    float sway = sinf(app.time * 1.2f + x * 0.01f) * 7.0f * s;
    float H = 170.0f * s, bend = 30.0f * s;
    const int N = 10;
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= N; ++i) {
        float u = (float)i / N;
        float px = x + bend * u * u + sway * u * u, py = y + H * u, w = (8.0f - 3.5f * u) * s;
        if (i % 2) setColor(0.52f, 0.35f, 0.16f); else setColor(0.45f, 0.29f, 0.12f);
        glVertex2f(px - w, py); glVertex2f(px + w, py);
    }
    glEnd();
    float tx = x + bend + sway, ty = y + H;
    setColor(0.33f, 0.21f, 0.09f);
    for (int i = 1; i < N; ++i) {
        float u = (float)i / N;
        float px = x + bend * u * u + sway * u * u, py = y + H * u, w = (8.0f - 3.5f * u) * s;
        drawLine(px - w, py, px + w, py + 3 * s, 1.5f);
    }
    // fronds: each is drawn in its own rotated coordinate system
    for (int side = 0; side < 2; ++side) {
        for (int i = 0; i < 4; ++i) {
            float ang = 5.0f + i * 27.0f + sinf(app.time * 1.6f + i + side * 2.0f) * 4.0f;
            float L = (74.0f - i * 6.0f) * s;
            glPushMatrix();
            glTranslatef(tx, ty, 0);
            glScalef(side == 0 ? 1.0f : -1.0f, 1.0f, 1.0f);
            glRotatef(ang, 0, 0, 1);
            if ((i + side) % 2) setColor(0.10f, 0.50f, 0.15f); else setColor(0.16f, 0.60f, 0.20f);
            glBegin(GL_TRIANGLE_FAN);
            glVertex2f(0, 0);
            glVertex2f(0.30f * L, 9 * s); glVertex2f(0.70f * L, 6 * s); glVertex2f(L, -20 * s);
            glVertex2f(0.65f * L, -1 * s); glVertex2f(0.30f * L, -2 * s);
            glEnd();
            glPopMatrix();
        }
    }
    setColor(0.40f, 0.26f, 0.10f);                              // coconuts
    drawCircle(tx - 6 * s, ty - 5 * s, 5 * s, 12); drawCircle(tx + 6 * s, ty - 6 * s, 5 * s, 12); drawCircle(tx, ty - 11 * s, 5 * s, 12);
}

// ------------------------------------------------------------ resort building
void drawResort(float x, float y, float s, float mix) {
    Color win = mixColor(rgb(0.55f, 0.80f, 0.95f), rgb(1.0f, 0.85f, 0.40f), mix);
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(s, s, 1);
    setColor(0.96f, 0.92f, 0.82f); drawRect(0, 0, 260, 150);                     // main block
    setColor(0.88f, 0.82f, 0.70f); drawRect(0, 0, 260, 14);
    setColor(0.75f, 0.30f, 0.25f); drawRect(-8, 150, 276, 12);                   // roof edge
    setColor(0.93f, 0.88f, 0.78f); drawRect(30, 162, 200, 40);                   // upper block
    setColor(0.75f, 0.30f, 0.25f); drawRect(22, 202, 216, 9);
    setColor(0.0f, 0.45f, 0.45f);  drawRect(60, 211, 140, 26);                   // sign board
    setColor(1, 1, 1);             drawTextCentered(130, 219, "SEASIDE RESORT", GLUT_BITMAP_HELVETICA_12);
    for (int i = 0; i < 4; ++i) { setColor(win); drawRect(45 + i * 45.0f, 170, 26, 24); setColor(0.5f, 0.4f, 0.3f); drawRect(45 + i * 45.0f, 168, 26, 3); }
    const float wx[4] = { 15, 60, 175, 220 };
    for (int i = 0; i < 4; ++i) {
        setColor(win); drawRect(wx[i], 90, 28, 38);
        setColor(0.5f, 0.4f, 0.3f); drawRect(wx[i] - 3, 88, 34, 4);
        setColor(0.5f, 0.4f, 0.3f); drawLine(wx[i] + 14, 90, wx[i] + 14, 128, 2);
        setColor(0.6f, 0.2f, 0.2f); drawRect(wx[i] - 3, 40, 34, 3);                    // lower balcony rails
        setColor(win); drawRect(wx[i], 44, 28, 30);
    }
    setColor(0.45f, 0.30f, 0.15f); drawRect(100, 0, 60, 74);                       // door
    setColor(win); drawRect(106, 6, 22, 60); drawRect(132, 6, 22, 60);
    for (int i = 0; i < 6; ++i) {                                                  // striped awning
        if (i % 2) setColor(0.9f, 0.2f, 0.2f); else setColor(1, 1, 1);
        drawQuad(92 + i * 12.0f, 90, 104 + i * 12.0f, 90, 108 + i * 12.0f, 76, 96 + i * 12.0f, 76);
    }
    glPopMatrix();
}

// ------------------------------------------------------------ waving flag of Bangladesh
void drawFlag(float x, float baseY, float poleH, float w, float h) {
    setColor(0.55f, 0.55f, 0.58f); drawRect(x - 1.5f, baseY, 3, poleH);
    setColor(0.9f, 0.8f, 0.3f);    drawCircle(x, baseY + poleH + 2, 3.5f, 10);
    float top = baseY + poleH - 2.0f;
    const int N = 12;
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= N; ++i) {
        float u = (float)i / N;
        float off = sinf(app.time * 4.0f + u * 5.0f) * 3.5f * u;
        setColor(0.0f, 0.42f, 0.31f);
        glVertex2f(x + w * u, top + off); glVertex2f(x + w * u, top - h + off);
    }
    glEnd();
    float off = sinf(app.time * 4.0f + 0.45f * 5.0f) * 3.5f * 0.45f;
    setColor(0.96f, 0.16f, 0.20f); drawCircle(x + w * 0.45f, top - h * 0.5f + off, h * 0.28f, 24);
}
