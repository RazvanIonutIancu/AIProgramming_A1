#include "raylib.h"
#include "game.h"
#include "database.h"


int main()
{
    // Tell the window to use vsync and work on high DPI displays
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

    // Create the window and OpenGL context
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Hello Raylib");


    // Load a texture from the resources directory
    //Texture wabbit = LoadTexture("wabbit_alpha.png");

    Database database;
    database.AddNpc();
    database.AddNpc();
    database.GetNpc(1).SetPosition(Vector2(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.1f));
    database.GetNpc(1).SetAngularVelocity(100.f);


    // game loop
    while (!WindowShouldClose())        // run the loop until the user presses ESCAPE or presses the Close button on the window
    {
        // drawing
        BeginDrawing();

        // Setup the back buffer for drawing (clear color and depth buffers)
        ClearBackground(WHITE);

        Game(database);



        // draw some text using the default font
        //DrawText("Hello Raylib", 200, 200, 20, WHITE);

        // draw our texture to the screen
        //DrawTexture(wabbit, 400, 200, WHITE);

        // end the frame and get ready for the next one  (display frame, poll input, etc...)
        EndDrawing();
    }

    // cleanup
    // unload our texture so it can be cleaned up
    //UnloadTexture(wabbit);

    // destroy the window and cleanup the OpenGL context
    CloseWindow();
    return 0;
}