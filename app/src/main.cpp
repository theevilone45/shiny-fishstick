#include <raylib.h>

int main()
{
    const int width = 800;
    const int height = 600;
    const char *message = "Hello World";
    const int fontSize = 40;

    InitWindow(width, height, "Hello World");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        const int textWidth = MeasureText(message, fontSize);
        const int x = (width - textWidth) / 2;
        const int y = (height - fontSize) / 2;
        DrawText(message, x, y, fontSize, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

