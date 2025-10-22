
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

// #include "raylib.h"

// #define JPC_ContactPointsCapacity 16 // Choose a reasonable fixed size

#include "JoltC/JoltC.h"

// #ifdef _MSC_VER
// 	#define unreachable() __assume(0)
// #else
// 	#define unreachable() __builtin_unreachable()
// #endif

// Layer definitions
enum {
    NON_MOVING = 0,
    MOVING = 1,
    NUM_LAYERS = 2
};

// Broad-phase layer definitions
enum {
    NON_MOVING_BP = 0,
    MOVING_BP = 1,
    NUM_LAYERS_BP = 2
};

int main(void)
{
    printf("init \n");
    JPC_RegisterDefaultAllocator();
	JPC_FactoryInit();
	JPC_RegisterTypes();



    // const int screenWidth = 800;
    // const int screenHeight = 450;
    // InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    // SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    // // Main game loop
    // while (!WindowShouldClose())    // Detect window close button or ESC key
    // {
    //     BeginDrawing();
    //         ClearBackground(RAYWHITE);
    //         DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
    //     EndDrawing();
    //     //----------------------------------------------------------------------------------
    // }
    // CloseWindow();        // Close window and OpenGL context
    return 0;
}