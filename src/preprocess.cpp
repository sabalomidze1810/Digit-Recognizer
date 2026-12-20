#include "preprocess.h"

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

    // 4. copy the digit into the middle, converting 0-255 to 0.0-1.0
    int offX = (28 - newW) / 2;
    int offY = (28 - newH) / 2;
    Color* data = (Color*)digit.data;
    for (int row = 0; row < newH; row++) {
        for (int col = 0; col < newW; col++) {
            pixels[(row + offY) * 28 + (col + offX)] = data[row * newW + col].r / 255.0f;
        }
    }

    UnloadImage(digit);
    return true;
}