// scene_manager.h - scene switching, update loop, HUD   [Member 4]
#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

void sceneInit();
void sceneUpdate(float dt);
void sceneDraw();
void sceneGoto(int index);
void sceneNext();
void scenePrev();
void sceneRestart();
const char* sceneName(int index);

#endif
