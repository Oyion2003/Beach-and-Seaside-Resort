// scene_manager.cpp - owns the six scenes, the update loop and the HUD   [Member 4]
#include "scene_manager.h"
#include <cstdio>
#include "common.h"
#include "interaction.h"
#include "journey.h"
#include "arrival.h"
#include "fishing.h"
#include "food.h"
#include "activities.h"
#include "sunset.h"

static const int SCENE_COUNT = 6;
static const char* NAMES[SCENE_COUNT] = {
    "The Journey Begins", "Welcome to Cox's Bazar", "Local Life and Fishing Culture",
    "Taste of Bangladesh", "Beach and Resort Activities", "Sunset and a Beautiful Goodbye"
};

const char* sceneName(int i) { return NAMES[(i < 0) ? 0 : (i >= SCENE_COUNT ? SCENE_COUNT - 1 : i)]; }

void sceneInit() {
    app.scene = 0; app.sceneTime = 0; app.time = 0; app.fade = 1.0f;
    app.sunsetBlend = 0; app.sunsetTarget = false; app.paused = false;
}

void sceneGoto(int index) {
    if (index < 0) index = 0;
    if (index >= SCENE_COUNT) index = SCENE_COUNT - 1;
    if (index == app.scene && app.sceneTime > 0.5f && index != 0) { /* allow re-entering to restart */ }
    app.scene = index;
    app.sceneTime = 0.0f;
    app.fade = 1.0f;
    app.infoTimer = 0.0f;
    app.paused = false;
    if (index == 4) activitiesReset();
}
void sceneNext() { if (app.scene < SCENE_COUNT - 1) sceneGoto(app.scene + 1); }
void scenePrev() { if (app.scene > 0) sceneGoto(app.scene - 1); }
void sceneRestart() {
    app.sunsetTarget = false; app.sunsetBlend = 0.0f;
    sceneGoto(0);
}

void sceneUpdate(float dt) {
    float target = app.sunsetTarget ? 1.0f : 0.0f;                       // smooth day <-> sunset change
    if (app.sunsetBlend < target) app.sunsetBlend = fminf(target, app.sunsetBlend + dt * 0.5f);
    if (app.sunsetBlend > target) app.sunsetBlend = fmaxf(target, app.sunsetBlend - dt * 0.5f);

    app.fade      = fmaxf(0.0f, app.fade - dt * 2.0f);
    app.infoTimer = fmaxf(0.0f, app.infoTimer - dt);
    app.clickAge += dt;

    if (!app.paused) {
        app.time += dt;
        app.sceneTime += dt;
        if (app.scene == 4) activitiesUpdate(dt);
    }
}

static std::string captionFor(int s) {
    switch (s) {
        case 0: return journeyCaption();
        case 1: return arrivalCaption();
        case 2: return fishingCaption();
        case 3: return foodCaption();
        case 4: return activitiesCaption();
        default: return sunsetCaption();
    }
}

static void drawHUD() {
    // caption bar
    std::string cap = captionFor(app.scene);
    setColor(0, 0, 0, 0.58f); drawRect(0, 0, WORLD_W, 34);
    void* f = GLUT_BITMAP_HELVETICA_18;
    if (textWidth(cap, f) > 970.0f) f = GLUT_BITMAP_HELVETICA_12;
    setColor(1, 1, 1); drawTextCentered(WORLD_W * 0.5f, 11, cap, f);

    // scene title (top-left)
    char buf[96];
    snprintf(buf, sizeof(buf), "Scene %d/6:  %s", app.scene + 1, sceneName(app.scene));
    std::string title = buf;
    setColor(0, 0, 0, 0.50f); drawRect(8, WORLD_H - 36, textWidth(title) + 22, 28);
    setColor(1, 1, 1);        drawText(19, WORLD_H - 29, title);

    // controls hint (top-right)
    const std::string hint = "N next | B back | R restart | Space pause | D day | S sunset | Esc exit";
    float hw = textWidth(hint, GLUT_BITMAP_HELVETICA_12);
    setColor(0, 0, 0, 0.42f); drawRect(WORLD_W - hw - 22, WORLD_H - 26, hw + 16, 20);
    setColor(1, 1, 1, 0.95f); drawText(WORLD_W - hw - 14, WORLD_H - 21, hint, GLUT_BITMAP_HELVETICA_12);

    if (app.paused) {
        setColor(0, 0, 0, 0.55f); drawRect(WORLD_W * 0.5f - 70, WORLD_H - 76, 140, 30);
        setColor(1, 0.9f, 0.3f);  drawTextCentered(WORLD_W * 0.5f, WORLD_H - 67, "|| PAUSED");
    }

    // title card on the very first seconds
    if (app.scene == 0 && app.sceneTime < 3.4f) {
        float a = 1.0f - smooth01((app.sceneTime - 2.4f) / 1.0f);
        setColor(0.03f, 0.10f, 0.2f, 0.62f * a); drawRect(180, 245, 640, 120);
        setColor(1.0f, 0.88f, 0.35f, a); drawRect(180, 245, 640, 3); drawRect(180, 362, 640, 3);
        setColor(1, 1, 1, a);
        drawTextCentered(500, 325, "A Day at Cox's Bazar", GLUT_BITMAP_TIMES_ROMAN_24);
        drawTextCentered(500, 298, "A Bangladeshi Coastal Adventure", GLUT_BITMAP_HELVETICA_18);
        drawTextCentered(500, 266, "Computer Graphics  -  Group 9  -  Topic 16", GLUT_BITMAP_HELVETICA_12);
    }
}

void sceneDraw() {
    switch (app.scene) {
        case 0: journeyDraw();    break;
        case 1: arrivalDraw();    break;
        case 2: fishingDraw();    break;
        case 3: foodDraw();       break;
        case 4: activitiesDraw(); break;
        default: sunsetDraw();    break;
    }
    // evening tint when sunset mode is on
    float mix = skyMix();
    if (mix > 0.01f) { setColor(0.20f, 0.05f, 0.25f, 0.28f * mix); drawRect(0, 0, WORLD_W, WORLD_H); }

    if (app.fade > 0.0f) { setColor(0, 0, 0, app.fade); drawRect(0, 0, WORLD_W, WORLD_H); }
    drawClickRipple();
    drawHUD();
    drawInfoBox();
}
