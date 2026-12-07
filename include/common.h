// common.h - shared types, global state and drawing helpers
#ifndef COMMON_H
#define COMMON_H

#include <GL/freeglut.h>
#include <cmath>
#include <string>

// Set to 0 if the window fails to open on an old graphics driver (disables anti-aliasing)
#ifndef USE_MSAA
  #if defined(__APPLE__)
    #define USE_MSAA 0      // FreeGLUT on XQuartz often cannot create multisampled windows
  #else
    #define USE_MSAA 1
  #endif
#endif

// Windows' gl.h is OpenGL 1.1 only and does not define this constant
#ifndef GL_MULTISAMPLE
#define GL_MULTISAMPLE 0x809D
#endif

const int   WORLD_W   = 1000;
const int   WORLD_H   = 600;
const float PI_F      = 3.14159265f;
const float HORIZON_Y = 330.0f;   // where sky meets sea
const float SHORE_Y   = 190.0f;   // average waterline on the sand

struct Color { float r, g, b; };
Color rgb(float r, float g, float b);
Color mixColor(const Color& a, const Color& b, float t);
Color shade(const Color& c, float k);

// ---------------- global application state ----------------
struct AppState {
    int   scene        = 0;      // 0..5
    bool  paused       = false;
    bool  sunsetTarget = false;  // D / S keys
    float sunsetBlend  = 0.0f;   // 0 = day, 1 = sunset
    float time         = 0.0f;   // running animation time (stops when paused)
    float sceneTime    = 0.0f;   // time since current scene started
    float fade         = 1.0f;   // black fade-in on scene change
    std::string info;            // text of the info pop-up
    float infoTimer    = 0.0f;
    float clickX = 0, clickY = 0, clickAge = 99.0f;
    int   winW = WORLD_W, winH = WORLD_H;
    int   vpX = 0, vpY = 0, vpW = WORLD_W, vpH = WORLD_H;   // letter-boxed viewport
};
extern AppState app;

// ---------------- math helpers ----------------
float clampf(float v, float lo, float hi);
float lerpf(float a, float b, float t);
float smooth01(float t);
float skyMix();                  // current day->sunset blend (0..1)
bool  pointInRect(float px, float py, float x, float y, float w, float h);

// ---------------- 2D primitives ----------------
void setColor(const Color& c, float a = 1.0f);
void setColor(float r, float g, float b, float a = 1.0f);
void drawRect(float x, float y, float w, float h);
void drawRectGradient(float x, float y, float w, float h, const Color& bottom, const Color& top);
void drawCircle(float cx, float cy, float r, int seg = 40);
void drawEllipse(float cx, float cy, float rx, float ry, int seg = 40);
void drawArc(float cx, float cy, float r, float a0Deg, float a1Deg, int seg = 24);   // filled sector
void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3);
void drawQuad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4);
void drawLine(float x1, float y1, float x2, float y2, float width = 1.0f);

// ---------------- text ----------------
void  drawText(float x, float y, const std::string& s, void* font = GLUT_BITMAP_HELVETICA_18);
float textWidth(const std::string& s, void* font = GLUT_BITMAP_HELVETICA_18);
void  drawTextCentered(float cx, float y, const std::string& s, void* font = GLUT_BITMAP_HELVETICA_18);

// ---------------- characters ----------------
enum PersonStyle { STYLE_MALE, STYLE_FEMALE, STYLE_FISHER, STYLE_VENDOR };
struct PersonLook { Color shirt, pants, skin, hair; PersonStyle style; };

PersonLook lookRafi();
PersonLook lookDad();
PersonLook lookMom();
PersonLook lookSister();
PersonLook lookFisher(int variant);
PersonLook lookVendor();
PersonLook lookTourist(int variant);

// (x,y) = feet position, s = scale (1.0 ~ 100 px tall), walk = walk-cycle phase (radians, 0 = standing),
// armRaise > 0 forces the near arm to that angle in degrees (0 = hanging, 90 = pointing forward)
void drawPerson(float x, float y, float s, const PersonLook& look, float walk, bool facingRight,
                bool sit = false, float armRaise = 0.0f);
void personHandPos(float x, float y, float s, bool facingRight, float armAngleDeg, float& hx, float& hy);

#endif
