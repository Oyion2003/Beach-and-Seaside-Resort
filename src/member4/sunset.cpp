// sunset.cpp - Scene 6: Sunset and a Beautiful Goodbye   [Member 4]
#include "sunset.h"
#include "beach.h"
#include "fishing.h"

const char* sunsetCaption() {
    float t = app.sceneTime;
    if (t < 8.5f)  return "The family watches the sun set slowly over the Bay of Bengal.";
    if (t < 11.0f) return "Rafi takes a photograph to remember this perfect day.";
    return "Discover Bangladesh. Love Our Nature. Protect Our Coast.";
}

static void drawStars(float alpha) {
    if (alpha <= 0.0f) return;
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 60; ++i) {
        float x = fmodf(i * 173.0f + 31.0f, 1000.0f), y = 380.0f + fmodf(i * 97.0f, 210.0f);
        float tw = 0.6f + 0.4f * sinf(app.time * 3.0f + i);
        setColor(1, 1, 0.9f, alpha * tw);
        glVertex2f(x, y);
    }
    glEnd();
}

// small polaroid showing the photograph Rafi took
static void drawPhoto(float x, float y, float s, float rot) {
    glPushMatrix(); glTranslatef(x, y, 0); glRotatef(rot, 0, 0, 1); glScalef(s, s, 1);
    setColor(0, 0, 0, 0.25f); drawRect(-58, -72, 124, 148);
    setColor(1, 1, 1);        drawRect(-60, -70, 120, 144);
    drawRectGradient(-52, -30, 104, 94, rgb(1.0f, 0.55f, 0.2f), rgb(0.35f, 0.15f, 0.45f));
    setColor(1.0f, 0.85f, 0.3f); drawCircle(10, -2, 15, 20);
    setColor(0.25f, 0.12f, 0.35f); drawRect(-52, -30, 104, 24);
    setColor(0.05f, 0.03f, 0.08f); drawTriangle(-30, -6, -6, -6, -22, 8);
    setColor(0.3f, 0.3f, 0.3f);    drawTextCentered(0, -52, "Cox's Bazar", GLUT_BITMAP_HELVETICA_12);
    glPopMatrix();
}

void sunsetDraw() {
    const float mix = skyMix();
    const float t = app.sceneTime;

    drawBeachBackdrop(mix);
    drawStars(clampf((mix - 0.8f) * 5.0f, 0.0f, 1.0f));
    drawPalmTree(60, 95, 1.25f);
    drawPalmTree(950, 110, 1.15f);

    // boats sailing home (dark silhouettes)
    Color dark = rgb(0.10f, 0.05f, 0.12f);
    drawBoat(fmodf(120.0f + 15.0f * app.time, 1300.0f) - 150.0f, 270, 0.80f, true, dark, dark, app.time);
    drawBoat(1150.0f - fmodf(500.0f + 11.0f * app.time, 1300.0f), 298, 0.55f, false, dark, dark, app.time + 2.0f);

    // family on the sand, watching the sunset
    drawPerson(300, 70, 1.22f, lookDad(),    0.0f, true);
    drawPerson(365, 66, 1.12f, lookMom(),    0.0f, true);
    drawPerson(425, 62, 0.85f, lookSister(), 0.0f, true, false, 0.0f);

    // Rafi with his phone/camera
    float rx = 500.0f, ry = 55.0f, rs = 1.12f;
    float arm = (t > 7.0f) ? 118.0f : 0.0f;
    float arm2 = (t > 7.0f) ? lerpf(0.0f, 118.0f, smooth01((t - 7.0f) / 1.0f)) : 0.0f;
    (void)arm;
    drawPerson(rx, ry, rs, lookRafi(), 0.0f, true, false, arm2 > 1.0f ? arm2 : 0.0f);
    if (arm2 > 1.0f) {
        float hx, hy; personHandPos(rx, ry, rs, true, arm2, hx, hy);
        setColor(0.1f, 0.1f, 0.12f); drawRect(hx - 2, hy - 9, 9, 17);
        setColor(0.5f, 0.75f, 0.95f); drawRect(hx - 1, hy - 7, 6, 13);
    }

    // camera flash
    if (t > 9.0f && t < 9.45f) {
        float a = 1.0f - (t - 9.0f) / 0.45f;
        setColor(1, 1, 1, 0.85f * a); drawRect(0, 0, WORLD_W, WORLD_H);
    }
    // photo pops up after the flash
    if (t > 9.5f) drawPhoto(860, 135, smooth01((t - 9.5f) / 0.5f), 6.0f);

    // final message
    if (t > 11.0f) {
        float a = smooth01((t - 11.0f) / 1.5f);
        setColor(0.04f, 0.02f, 0.10f, 0.55f * a); drawRect(110, 395, 780, 130);
        setColor(1.0f, 0.85f, 0.3f, a);           drawRect(110, 395, 780, 3); drawRect(110, 522, 780, 3);
        setColor(1, 1, 1, a);
        drawTextCentered(500, 490, "Discover Bangladesh.", GLUT_BITMAP_TIMES_ROMAN_24);
        drawTextCentered(500, 460, "Love Our Nature.  Protect Our Coast.", GLUT_BITMAP_TIMES_ROMAN_24);
        setColor(1.0f, 0.85f, 0.3f, a);
        drawTextCentered(500, 421, "Bangladesh Amar Ohongkar  -  Bangladesh is my pride", GLUT_BITMAP_HELVETICA_18);
        drawTextCentered(500, 404, "THE END  -  press R to watch again", GLUT_BITMAP_HELVETICA_12);
    }
}

bool sunsetClick(float wx, float wy, std::string& info) {
    float mix = skyMix();
    float sx = sunX(mix), sy = sunY(mix);
    if ((wx - sx) * (wx - sx) + (wy - sy) * (wy - sy) < 90.0f * 90.0f) {
        info = "Sunsets over the Bay of Bengal paint the sky in gold, orange and purple.";
        return true;
    }
    if (pointInRect(wx, wy, 480, 55, 110, 140)) { info = "Rafi captures the memory of a perfect day on the coast."; return true; }
    if (pointInRect(wx, wy, 270, 60, 190, 150)) { info = "The family ends the day together, grateful for the beauty of Bangladesh."; return true; }
    if (pointInRect(wx, wy, 0, 250, WORLD_W, 90)) { info = "Fishing boats return home in the evening with the day's catch."; return true; }
    if (app.sceneTime > 9.5f && pointInRect(wx, wy, 790, 60, 140, 160)) { info = "A photograph to remember Cox's Bazar."; return true; }
    return false;
}
