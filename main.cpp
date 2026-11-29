#include "raylib.h"

int main()
{
	InitWindow(800, 450, "Crazy Bird Challenge");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(SKYBLUE);
		DrawText("Crazy Bird Challenge", 220, 200, 30, BLACK);
		EndDrawing();
	}

	CloseWindow();
	return 0;
}
