// food.h
#ifndef FOOD_H
#define FOOD_H
#include <string>
#include "common.h"

void foodDraw();
const char* foodCaption();
bool foodClick(float wx, float wy, std::string& info);

#endif
