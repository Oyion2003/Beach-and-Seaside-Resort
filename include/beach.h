// beach.h - shared coastal scenery (sky, sun, sea, sand, palms, resort ...)   [Member 2]
#ifndef BEACH_H
#define BEACH_H
#include "common.h"

float sunX(float mix);
float sunY(float mix);
float shoreY(float x);

void drawSkyBackground(float mix);
void drawSun(float mix);
void drawClouds(float mix);
void drawBirds();
void drawSea(float mix);
void drawSand(float mix);
void drawBeachBackdrop(float mix);          // sky + sun + clouds + birds + sea + sand

void drawPalmTree(float x, float y, float s);
void drawResort(float x, float y, float s, float mix);
void drawFlag(float x, float baseY, float poleH, float w, float h);   // waving Bangladesh flag
void drawCloud(float x, float y, float s, const Color& c);

#endif
