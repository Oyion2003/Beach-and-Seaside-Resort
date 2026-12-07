// activities.h
#ifndef ACTIVITIES_H
#define ACTIVITIES_H
#include <string>
#include "common.h"

void activitiesDraw();
bool activitiesClick(float wx, float wy, std::string& info);
void activitiesReset();
void activitiesUpdate(float dt);
const char* activitiesCaption();
#endif
