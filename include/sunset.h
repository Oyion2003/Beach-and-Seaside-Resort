// sunset.h
#ifndef SUNSET_H
#define SUNSET_H
#include <string>
#include "common.h"

void sunsetDraw();
bool sunsetClick(float wx, float wy, std::string& info);
const char* sunsetCaption();
#endif
