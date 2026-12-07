// interaction.h - keyboard, mouse and pop-up info box   [Member 4]
#ifndef INTERACTION_H
#define INTERACTION_H
#include <string>

void keyboardCallback(unsigned char key, int x, int y);
void specialCallback(int key, int x, int y);
void mouseCallback(int button, int state, int x, int y);
void showInfo(const std::string& text);
void drawInfoBox();
void drawClickRipple();

#endif
