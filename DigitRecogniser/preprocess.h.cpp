#pragma once
#include "raylib.h"

// Smallest rectangle containing all ink (bright pixels).
// Returns false if the canvas is empty.
bool findBoundingBox(const Image& img, int& minX, int& minY, int& maxX, int& maxY);