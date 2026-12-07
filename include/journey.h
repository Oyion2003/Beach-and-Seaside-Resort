// journey.h
#ifndef JOURNEY_H
#define JOURNEY_H
#include <string>
#include "common.h"

void journeyDraw();
bool journeyClick(float wx, float wy, std::string& info);
const char* journeyCaption();
#endif
