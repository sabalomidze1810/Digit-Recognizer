#include "ui.h"

bool drawButton(const Button& b) {
    Vector2 m = GetMousePosition();
    bool hover = CheckCollisionPointRec(m, b.rect);
    DrawRectangleRec(b.rect, hover ? LIGHTGRAY : GRAY);
    DrawRectangleLinesEx(b.rect, 2, DARKGRAY);
    int tw = MeasureText(b.text, 20);
    DrawText(b.text, (int)(b.rect.x + (b.rect.width - tw) / 2),
        (int)(b.rect.y + 10), 20, BLACK);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}