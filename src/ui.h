#pragma once
#include "raylib.h"

struct Button {
    Rectangle rect;
    const char* text;
};

// Draws the button, returns true if it was clicked this frame.
bool drawButton(const Button& b);
