#include "preprocess.h"
#include<cmath>
bool findBoundingBox(const Image& img, int& minX, int& minY, int& maxX, int& maxY) {
    Color* data = (Color*)img.data;
    minX = img.width;  minY = img.height;
    maxX = -1;         maxY = -1;

    for (int row = 0; row < img.height; row++) {
        for (int col = 0; col < img.width; col++) {
            Color c = data[row * img.width + col];
            if (c.r > 128) {
                if (col < minX) minX = col;
                if (col > maxX) maxX = col;
                if (row < minY) minY = row;
                if (row > maxY) maxY = row;
            }
        }
    }
    return maxX >= 0;
}

bool preprocess(const Image& img, float pixels[784]) {
    int x0, y0, x1, y1;
    if (!findBoundingBox(img, x0, y0, x1, y1)) return false;

    int w = x1 - x0 + 1;
    int h = y1 - y0 + 1;

    // 1. crop the digit out of the canvas
    Image digit = ImageFromImage(img, { (float)x0, (float)y0, (float)w, (float)h });

    // 2. scale so the longest side is 20 px (keep proportions)
    float scale = 20.0f / (w > h ? w : h);
    int newW = (int)(w * scale + 0.5f);
    int newH = (int)(h * scale + 0.5f);
    if (newW < 1) newW = 1;
    if (newH < 1) newH = 1;
    ImageResize(&digit, newW, newH);
    ImageFormat(&digit, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

    // 3. start with an empty (black) 28x28 grid
    for (int i = 0; i < 784; i++) pixels[i] = 0.0f;

    // 4. center of mass of the resized digit (brightness-weighted average position)
    Color* data = (Color*)digit.data;
    float sum = 0, sx = 0, sy = 0;
    for (int row = 0; row < newH; row++) {
        for (int col = 0; col < newW; col++) {
            float v = data[row * newW + col].r / 255.0f;
            sum += v;
            sx += v * col;
            sy += v * row;
        }
    }
    float cx = (sum > 0) ? sx / sum : newW / 2.0f;
    float cy = (sum > 0) ? sy / sum : newH / 2.0f;

    // 5. put the center of mass at (14, 14), but keep the digit inside 28x28
    int offX = (int)roundf(14.0f - cx);
    int offY = (int)roundf(14.0f - cy);
    if (offX < 0) offX = 0;
    if (offY < 0) offY = 0;
    if (offX > 28 - newW) offX = 28 - newW;
    if (offY > 28 - newH) offY = 28 - newH;

    // 6. copy into the grid, converting 0-255 to 0.0-1.0
    for (int row = 0; row < newH; row++) {
        for (int col = 0; col < newW; col++) {
            pixels[(row + offY) * 28 + (col + offX)] = data[row * newW + col].r / 255.0f;
        }
    }

    UnloadImage(digit);
    return true;
}