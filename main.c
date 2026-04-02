#include <time.h>
#include <stdlib.h>
#include <raylib.h>
#include <stdbool.h>
#include <iso646.h>
#include "pycray.h"

int main(void) {
    /* Set a random number (based on the hour) */ 
    srand(time(NULL));

    InitWindow(640*2, 480*2, "funnsies");
    SetTargetFPS(60);

    /* Set flags (fullscreen and vsync) */
    // SetWindowState(FLAG_FULLSCREEN_MODE);
    SetWindowState(FLAG_VSYNC_HINT);
    HideCursor();

    /* Define some variables */
    Texture png = LoadTexture("img/png.png");
    Texture bg = LoadTexture("img/bg.png");

    Rectangle random_location_rect = {500, 500, 100, 100};

    Rectangle selection_rect = {0, 0, 0, 0};
    Vector2 selection_rect_start = {0};
    Vector2 selection_rect_end = {0};
   
    Vector2 x = {600, 600};
    Vector2 y = {600, 800};
    Vector2 z = {800, 600};
    Vector2 a = {800, 800};

    Rectangle x_rect = {x.x - 5, x.y - 5, 20, 20};
    Rectangle y_rect = {y.x - 5, y.y - 5, 20, 20};
    Rectangle z_rect = {z.x - 5, z.y - 5, 20, 20};
    Rectangle a_rect = {a.x - 5, a.y - 5, 20, 20};

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexture(bg, 0, 0, WHITE);
        DrawTexture(png, 0, 0, WHITE);
        DrawRectangleGradientEx((Rectangle){0, 0, 300, 300}, RED, GREEN, SELECTION, BLACK_OVERLAY);

        DrawTriangle(x, y, z, RED);
        DrawTriangle(z, y, a, RED);
        
        DrawRectangleRec(x_rect, WHITE);
        DrawRectangleRec(y_rect, RAYWHITE);
        DrawRectangleRec(z_rect, GRAY);
        DrawRectangleRec(a_rect, DARKGRAY);

        DrawRectangleRec(random_location_rect, DARKPURPLE);

        DrawRectangleV(GetMousePosition(), (Vector2){20, 20}, RAYWHITE);

        DrawFPS(0, 0);
        DrawText(TextFormat("x: %f %f", x.x, x.y), 0, 20, 20, WHITE);
        DrawText(TextFormat("y: %f %f", y.x, y.y), 0, 40, 20, RAYWHITE);
        DrawText(TextFormat("z: %f %f", z.x, z.y), 0, 60, 20, GRAY);
        DrawText(TextFormat("a: %f %f", a.x, a.y), 0, 80, 20, DARKGRAY);

        /* When mouse is overlapping the rectangle, move it to a random location */
        if (IsVector2OverlappingRectangle((Vector2){GetMousePosition().x, GetMousePosition().y},random_location_rect) 
            and IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            random_location_rect.x = rand() % GetScreenWidth()  - 99;
            random_location_rect.y = rand() % GetScreenHeight() - 99;
        }
        else if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
            selection_rect_start = GetMousePosition(); 
        }
        else if (IsMouseButtonReleased(MOUSE_RIGHT_BUTTON)) {
            selection_rect_end = GetMousePosition(); 
        }
        else if (IsMouseButtonUp(MOUSE_RIGHT_BUTTON)) {
            Rectangle selection_rect = {selection_rect_start.x, selection_rect_start.y, selection_rect_end.x - selection_rect_start.x, selection_rect_end.y - selection_rect_start.y};
            DrawRectangleRec(selection_rect, SELECTION);
        }
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) and IsVector2OverlappingRectangle(GetMousePosition(), x_rect)) {
            x.x = GetMousePosition().x;
            x_rect.x = x.x - x_rect.width/2;
            x.y = GetMousePosition().y;
            x_rect.y = x.y - x_rect.height/2;
        }
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) and IsVector2OverlappingRectangle(GetMousePosition(), y_rect)) {
            y.x = GetMousePosition().x;
            y_rect.x = y.x - y_rect.width/2;
            y.y = GetMousePosition().y;
            y_rect.y = y.y - y_rect.height/2;
        }
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) and IsVector2OverlappingRectangle(GetMousePosition(), z_rect)) {
            z.x = GetMousePosition().x;
            z_rect.x = z.x - z_rect.width/2;
            z.y = GetMousePosition().y;
            z_rect.y = z.y - z_rect.height/2;
        }
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) and IsVector2OverlappingRectangle(GetMousePosition(), a_rect)) {
            a.x = GetMousePosition().x;
            a_rect.x = a.x - a_rect.width/2;
            a.y = GetMousePosition().y;
            a_rect.y = a.y - a_rect.height/2;
        }

        EndDrawing();
    }
    CloseWindow();
    
}
