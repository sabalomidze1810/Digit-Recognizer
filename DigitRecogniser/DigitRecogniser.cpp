#include "raylib.h"
#include "preprocess.h"

// ---- Button struct (required topic: structs) ----
struct Button {
    Rectangle rect;
    const char* text;
};

// ---- App state (required topic: enums) ----
enum AppState { DRAWING, SHOWING_RESULT };

// ---- Fake classify until Saba's is ready ----
int classify(const float pixels[784]) { return 7; }

// ---- Draw a button and tell if it was clicked ----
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

int main() {
    InitWindow(700, 440, "Digit Recognizer");
    SetTargetFPS(60);

    const int CANVAS_SIZE = 280;
    const Rectangle canvasArea = { 40, 60, CANVAS_SIZE, CANVAS_SIZE };

    RenderTexture2D canvas = LoadRenderTexture(CANVAS_SIZE, CANVAS_SIZE);
    BeginTextureMode(canvas);
    ClearBackground(BLACK);   // MNIST style: white ink on black
    EndTextureMode();

    Button clearBtn = { { 360, 360, 120, 40 }, "Clear" };
    Button guessBtn = { { 500, 360, 120, 40 }, "Guess" };

    AppState state = DRAWING;
    int result = -1;
    float pixels[784] = { 0 };
    Vector2 prev = { 0, 0 };
    bool wasDrawing = false;

    while (!WindowShouldClose()) {
        Vector2 m = GetMousePosition();
        Vector2 local = { m.x - canvasArea.x, m.y - canvasArea.y };

        // ---- Drawing (only inside the canvas, only in DRAWING state) ----
        if (state == DRAWING && IsMouseButtonDown(MOUSE_BUTTON_LEFT)
            && CheckCollisionPointRec(m, canvasArea)) {
            BeginTextureMode(canvas);
            if (wasDrawing) DrawLineEx(prev, local, 20, WHITE);
            DrawCircleV(local, 10, WHITE);
            EndTextureMode();
            prev = local;
            wasDrawing = true;
        }
        else {
            wasDrawing = false;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Draw a digit", 40, 20, 24, DARKGRAY);
        DrawTextureRec(canvas.texture, { 0, 0, CANVAS_SIZE, -CANVAS_SIZE },
            { canvasArea.x, canvasArea.y }, WHITE);
        DrawRectangleLinesEx(canvasArea, 2, DARKGRAY);

        if (drawButton(clearBtn)) {
            BeginTextureMode(canvas);
            ClearBackground(BLACK);
            EndTextureMode();
            state = DRAWING;
            result = -1;
        }
        if (drawButton(guessBtn)) {
            Image img = LoadImageFromTexture(canvas.texture);
            ImageFlipVertical(&img);
            ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

            if (preprocess(img, pixels)) {
                result = classify(pixels);
            }
            else {
                result = -1;   // empty canvas
            }
            UnloadImage(img);
            state = SHOWING_RESULT;
        }

        if (state == SHOWING_RESULT) {
            DrawText("I think it is:", 360, 70, 24, DARKGRAY);
            DrawText(TextFormat("%d", result), 400, 100, 80, MAROON);

            DrawText("What the computer sees (28x28):", 360, 195, 16, DARKGRAY);
            for (int row = 0; row < 28; row++) {
                for (int col = 0; col < 28; col++) {
                    unsigned char v = (unsigned char)(pixels[row * 28 + col] * 255);
                    DrawRectangle(360 + col * 3, 220 + row * 3, 3, 3, { v, v, v, 255 });
                }
            }
        }
        EndDrawing();
    }

    UnloadRenderTexture(canvas);
    CloseWindow();
    return 0;
}