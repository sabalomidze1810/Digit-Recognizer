#include <vector>
#include "mnist.h"
#include "classifier.h"
#include "raylib.h"
#include "preprocess.h"
#include "ui.h"

// ---- App state (required topic: enums) ----
enum AppState { DRAWING, SHOWING_RESULT };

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

    std::vector<Sample> train;
    bool trainLoaded = loadMnist("data/train-images.idx3-ubyte",
                                 "data/train-labels.idx1-ubyte", train);
    if (!trainLoaded) {
        trainLoaded = loadMnist("../data/train-images.idx3-ubyte",
                                "../data/train-labels.idx1-ubyte", train);
    }
    if (!trainLoaded) {
        TraceLog(LOG_ERROR, "MNIST not loaded, check the data folder and file names");
    }

    while (!WindowShouldClose()) {
        Vector2 m = GetMousePosition();
        Vector2 local = { m.x - canvasArea.x, m.y - canvasArea.y };

        // ---- Drawing (only inside the canvas, only in DRAWING state) ----
        if (state == DRAWING && IsMouseButtonDown(MOUSE_BUTTON_LEFT)
            && CheckCollisionPointRec(m, canvasArea)) {
            BeginTextureMode(canvas);
            if (wasDrawing) DrawLineEx(prev, local, 24, WHITE);
            DrawCircleV(local, 12, WHITE);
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

            if (!train.empty() && preprocess(img, pixels)) {
                result = classify(pixels, train);
            }
            else {
                result = -1;
            }
            UnloadImage(img);
            state = SHOWING_RESULT;
        }

        if (state == SHOWING_RESULT) {
            if (result < 0) {
                DrawText("Draw a digit first!", 360, 80, 24, MAROON);
            }
            else {
                DrawText("I think it is:", 360, 70, 24, DARKGRAY);
                DrawText(TextFormat("%d", result), 400, 100, 80, MAROON);
            }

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