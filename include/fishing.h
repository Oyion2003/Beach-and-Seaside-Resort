// fishing.h
#ifndef FISHING_H
#define FISHING_H
#include <string>
#include "common.h"

void fishingDraw();
const char* fishingCaption();
bool fishingClick(float wx, float wy, std::string& info);
void drawBoat(float x, float y, float s, bool facingRight, const Color& hull, const Color& sail, float t);
#endif
