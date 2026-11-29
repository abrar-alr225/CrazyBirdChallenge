#include "raylib.h"

int main()
{
	InitWindow(800, 450, "Crazy Bird Challenge");
	SetTargetFPS(60);

	Color navy = { 25, 36, 61, 255 };
	Color cream = { 247, 231, 206, 255 };
	Color pink = { 233, 181, 206, 255 };
	Color brown = { 150, 118, 99, 255 };
	Color ground = { 48, 61, 86, 255 };

	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(navy);

		// Moon
		DrawCircle(680, 90, 35, cream);
		DrawCircle(695, 78, 32, navy);

		// Stars
		DrawCircle(60, 70, 2, cream);
		DrawCircle(150, 120, 3, cream);
		DrawCircle(240, 60, 2, cream);
		DrawCircle(320, 150, 2, cream);
		DrawCircle(420, 85, 3, cream);
		DrawCircle(530, 130, 2, cream);
		DrawCircle(590, 50, 2, cream);
		DrawCircle(750, 170, 3, cream);

		// Ground
		DrawRectangle(0, 390, 800, 60, ground);

		// Slingshot
		DrawLineEx(Vector2{ 130, 390 }, Vector2{ 130, 320 }, 12, brown);

		DrawLineEx(Vector2{ 130, 320 }, Vector2{ 105, 285 }, 10, brown);

		DrawLineEx(Vector2{ 130, 320 }, Vector2{ 155, 285 }, 10, brown);

		// Elastic band
		DrawLine(105, 285, 130, 280, cream);
		DrawLine(130, 280, 155, 285, cream);

		// Bird
		DrawCircle(130, 280, 22, pink);
		DrawCircle(138, 274, 6, WHITE);
		DrawCircle(140, 274, 3, navy);

		// Beak
		DrawTriangle(
			Vector2{ 150, 278 },
			Vector2{ 150, 290 },
			Vector2{ 163, 284 },
			brown
		);

		// Title
		DrawText("Crazy Bird Challenge", 20, 20, 22, cream);

		EndDrawing();
	}

	CloseWindow();
	return 0;
}