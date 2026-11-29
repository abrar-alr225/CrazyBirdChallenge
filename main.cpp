#include "raylib.h"

int main()
{
	InitWindow(800, 450, "Crazy Bird Challenge");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(SKYBLUE);

		DrawCircle(150, 225, 20, YELLOW);
		DrawCircle(157, 218, 5, WHITE);
		DrawCircle(159, 218, 2, BLACK);
		DrawTriangle({ 168, 222 }, { 168, 232 },
			{ 180, 227 }, ORANGE);

		EndDrawing();
	}

	CloseWindow();
	return 0;
}
