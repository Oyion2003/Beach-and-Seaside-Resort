// common.cpp - drawing primitives, text helpers and the cartoon character drawer
#include "common.h"

AppState app;

// ------------------------------------------------------------ math
Color rgb(float r, float g, float b) { Color c = { r, g, b }; return c; }
float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
float lerpf(float a, float b, float t) { return a + (b - a) * t; }
float smooth01(float t) { t = clampf(t, 0.0f, 1.0f); return t * t * (3.0f - 2.0f * t); }

Color mixColor(const Color& a, const Color& b, float t) {
    t = clampf(t, 0.0f, 1.0f);
    return rgb(lerpf(a.r, b.r, t), lerpf(a.g, b.g, t), lerpf(a.b, b.b, t));
}
Color shade(const Color& c, float k) {
    return rgb(clampf(c.r * k, 0, 1), clampf(c.g * k, 0, 1), clampf(c.b * k, 0, 1));
}

float skyMix() {
    float m = app.sunsetBlend;
    if (app.scene == 5) {                       // last scene: the sun really sets
        float p = smooth01(app.sceneTime / 14.0f);
        if (p > m) m = p;
    }
    return m;
}

bool pointInRect(float px, float py, float x, float y, float w, float h) {
    return px >= x && px <= x + w && py >= y && py <= y + h;
}

// ------------------------------------------------------------ primitives
void setColor(const Color& c, float a) { glColor4f(c.r, c.g, c.b, a); }
void setColor(float r, float g, float b, float a) { glColor4f(r, g, b, a); }

void drawRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void drawRectGradient(float x, float y, float w, float h, const Color& bottom, const Color& top) {
    glBegin(GL_QUADS);
    setColor(bottom); glVertex2f(x, y); glVertex2f(x + w, y);
    setColor(top);    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void drawCircle(float cx, float cy, float r, int seg) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= seg; ++i) {
        float a = 2.0f * PI_F * i / seg;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

void drawEllipse(float cx, float cy, float rx, float ry, int seg) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= seg; ++i) {
        float a = 2.0f * PI_F * i / seg;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

void drawArc(float cx, float cy, float r, float a0Deg, float a1Deg, int seg) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= seg; ++i) {
        float a = (a0Deg + (a1Deg - a0Deg) * i / seg) * PI_F / 180.0f;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3);
    glEnd();
}

void drawQuad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3); glVertex2f(x4, y4);
    glEnd();
}

void drawLine(float x1, float y1, float x2, float y2, float width) {
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex2f(x1, y1); glVertex2f(x2, y2);
    glEnd();
}

// ------------------------------------------------------------ text
void drawText(float x, float y, const std::string& s, void* font) {
    glRasterPos2f(x, y);
    for (size_t i = 0; i < s.size(); ++i)
        glutBitmapCharacter(font, (unsigned char)s[i]);
}
float textWidth(const std::string& s, void* font) {
    return (float)glutBitmapLength(font, (const unsigned char*)s.c_str());
}
void drawTextCentered(float cx, float y, const std::string& s, void* font) {
    drawText(cx - textWidth(s, font) * 0.5f, y, s, font);
}

// ------------------------------------------------------------ character looks
static const Color SKIN = { 0.80f, 0.57f, 0.40f };

PersonLook lookRafi()   { PersonLook l = { rgb(0.15f, 0.45f, 0.85f), rgb(0.20f, 0.24f, 0.38f), SKIN, rgb(0.08f, 0.06f, 0.05f), STYLE_MALE }; return l; }
PersonLook lookDad()    { PersonLook l = { rgb(0.25f, 0.62f, 0.50f), rgb(0.26f, 0.26f, 0.32f), SKIN, rgb(0.20f, 0.20f, 0.22f), STYLE_MALE }; return l; }
PersonLook lookMom()    { PersonLook l = { rgb(0.85f, 0.22f, 0.30f), rgb(0.85f, 0.22f, 0.30f), SKIN, rgb(0.07f, 0.05f, 0.05f), STYLE_FEMALE }; return l; }
PersonLook lookSister() { PersonLook l = { rgb(0.98f, 0.76f, 0.18f), rgb(0.98f, 0.76f, 0.18f), SKIN, rgb(0.08f, 0.05f, 0.05f), STYLE_FEMALE }; return l; }
PersonLook lookFisher(int v) {
    Color shirts[3] = { rgb(0.80f, 0.78f, 0.68f), rgb(0.55f, 0.70f, 0.78f), rgb(0.78f, 0.55f, 0.40f) };
    Color lungi[3]  = { rgb(0.20f, 0.40f, 0.62f), rgb(0.55f, 0.20f, 0.25f), rgb(0.25f, 0.50f, 0.35f) };
    v = ((v % 3) + 3) % 3;
    PersonLook l = { shirts[v], lungi[v], shade(SKIN, 0.92f), rgb(0.1f, 0.08f, 0.07f), STYLE_FISHER };
    return l;
}
PersonLook lookVendor() { PersonLook l = { rgb(0.96f, 0.96f, 0.92f), rgb(0.25f, 0.52f, 0.30f), SKIN, rgb(0.15f, 0.12f, 0.1f), STYLE_VENDOR }; return l; }
PersonLook lookTourist(int v) {
    if (v % 2 == 0) { PersonLook l = { rgb(0.95f, 0.50f, 0.25f), rgb(0.30f, 0.45f, 0.65f), SKIN, rgb(0.1f, 0.08f, 0.07f), STYLE_MALE }; return l; }
    PersonLook l = { rgb(0.55f, 0.35f, 0.75f), rgb(0.55f, 0.35f, 0.75f), SKIN, rgb(0.09f, 0.06f, 0.05f), STYLE_FEMALE };
    return l;
}

// ------------------------------------------------------------ drawPerson
// The character is built from circles, rectangles and quads.  Every limb is drawn
// in its own local coordinate system: glTranslatef moves to the joint, glRotatef swings it.
void personHandPos(float x, float y, float s, bool right, float ang, float& hx, float& hy) {
    float a = ang * PI_F / 180.0f;
    float lx = 31.0f * sinf(a);
    float ly = 70.0f - 31.0f * cosf(a);
    hx = x + (right ? 1.0f : -1.0f) * s * lx;
    hy = y + s * ly;
}

void drawPerson(float x, float y, float s, const PersonLook& L, float walk, bool right, bool sit, float armRaise) {
    const bool  skirt  = (L.style != STYLE_MALE);
    const float sw     = sit ? 0.0f : sinf(walk) * 26.0f;
    const Color legCol = (!skirt || sit) ? L.pants : L.skin;
    const Color shoe   = rgb(0.22f, 0.14f, 0.10f);
    const Color sleeve = (L.style == STYLE_FISHER) ? L.skin : L.shirt;
    const float frontArm = (armRaise > 0.0f) ? armRaise : -sw * 0.9f;
    const float backArm  = sw * 0.9f;

    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(right ? s : -s, s, 1);
    if (sit) glTranslatef(0, -10, 0);

    // long hair behind the body (female)
    if (L.style == STYLE_FEMALE) { setColor(L.hair); drawRect(-15, 58, 10, 34); drawCircle(-10, 60, 5.5f, 12); }

    // back arm
    glPushMatrix(); glTranslatef(0, 70, 0); glRotatef(backArm, 0, 0, 1);
    setColor(shade(sleeve, 0.78f)); drawRect(-3.5f, -17, 7, 17);
    setColor(shade(L.skin, 0.80f)); drawRect(-3, -29, 6, 13); drawCircle(0, -31, 3.6f, 12);
    glPopMatrix();

    // legs
    for (int k = 0; k < 2; ++k) {
        float sh  = (k == 0) ? 0.78f : 1.0f;                // k=0 back leg, k=1 front leg
        float ang = (k == 0) ? -sw : sw;
        glPushMatrix(); glTranslatef(0, 38, 0);
        if (sit) {
            glRotatef(90, 0, 0, 1);
            setColor(shade(legCol, sh)); drawRect(-4, -34, 8, 34);
            glTranslatef(0, -34, 0); glRotatef(-90, 0, 0, 1);
            setColor(shade(legCol, sh)); drawRect(-4, -22, 8, 22);
            setColor(shoe); drawRect(-4, -28, 12, 7);
        } else {
            glRotatef(ang, 0, 0, 1);
            setColor(shade(legCol, sh)); drawRect(-4, -32, 8, 32);
            setColor(shoe); drawRect(-4, -38, 12, 7);
        }
        glPopMatrix();
    }

    // skirt / dress / lungi
    if (skirt && !sit) {
        setColor(L.pants);
        drawQuad(-11, 42, 11, 42, 15, 14, -15, 14);
        if (L.style == STYLE_FISHER || L.style == STYLE_VENDOR) {   // lungi check pattern
            setColor(shade(L.pants, 1.35f), 0.7f);
            drawLine(-9, 40, -12, 16, 1.5f); drawLine(0, 40, 0, 15, 1.5f); drawLine(9, 40, 12, 16, 1.5f);
        }
    }

    // torso, neck
    setColor(L.shirt); drawRect(-11, 38, 22, 37);
    if (L.style == STYLE_FISHER) { setColor(shade(L.shirt, 0.8f)); drawRect(-11, 38, 22, 6); }
    if (L.style == STYLE_VENDOR) { setColor(1, 1, 1); drawRect(-11, 38, 22, 5); setColor(0.85f, 0.2f, 0.2f); drawRect(-11, 44, 22, 5); }  // apron stripe
    setColor(L.skin); drawRect(-3, 72, 6, 7);

    // head
    setColor(L.hair); drawCircle(-1.5f, 89, 12.0f, 24);
    setColor(L.skin); drawCircle(2, 85, 11.0f, 24);
    setColor(0.1f, 0.1f, 0.1f); drawCircle(6.5f, 87, 1.8f, 8);
    setColor(0.65f, 0.25f, 0.2f); drawRect(5, 80.5f, 5, 1.4f);                      // mouth
    if (L.style == STYLE_FEMALE) { setColor(0.9f, 0.1f, 0.15f); drawCircle(10.5f, 91, 1.1f, 6); }  // bindi
    if (L.style == STYLE_FISHER) {                       // straw hat
        setColor(0.90f, 0.78f, 0.38f); drawTriangle(-20, 94, 20, 94, 0, 120);
        setColor(0.72f, 0.58f, 0.25f); drawRect(-20, 93, 40, 3);
    }
    if (L.style == STYLE_VENDOR) {                       // white skull cap
        setColor(1, 1, 1); drawArc(1, 91, 11.5f, 0, 180, 16);
    }

    // front arm
    glPushMatrix(); glTranslatef(0, 70, 0); glRotatef(frontArm, 0, 0, 1);
    setColor(sleeve); drawRect(-3.5f, -17, 7, 17);
    setColor(L.skin); drawRect(-3, -29, 6, 13); drawCircle(0, -31, 3.6f, 12);
    glPopMatrix();

    glPopMatrix();
}
