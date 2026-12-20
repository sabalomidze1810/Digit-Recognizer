#pragma once
#include "raylib.h"

// Smallest rectangle containing all ink (bright pixels).
// Returns false if the canvas is empty.
bool findBoundingBox(const Image& img, int& minX, int& minY, int& maxX, int& maxY);
// Crops, scales to 20px, centers in 28x28, fills pixels[784] with 0.0-1.0.
// Returns false if the canvas is empty.
bool preprocess(const Image& img, float pixels[784]);