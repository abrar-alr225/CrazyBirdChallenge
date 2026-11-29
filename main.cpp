#include "raylib.h"
#include <cmath>

struct GameConfig
{
	float gravity = 400.0f;
	float launchStrength = 6.0f;
	float maxPull = 100.0f;
	float birdRadius = 22.0f;
	int attemptCount = 3;
	float shotTimeout = 5.0f;
};

int main()
{
	InitWindow(800, 450, "Crazy Bird Challenge");
	SetTargetFPS(60);

	GameConfig config;

	Color navy = { 25, 36, 61, 255 };
	Color cream = { 247, 231, 206, 255 };
	Color pink = { 233, 181, 206, 255 };
	Color brown = { 150, 118, 99, 255 };
	Color ground = { 48, 61, 86, 255 };

	Vector2 anchor = { 130, 280 };
	Vector2 bird = anchor;
	Vector2 velocity = { 0, 0 };

	bool dragging = false;
	bool flying = false;

	float shotTime = 0.0f;

	while (!WindowShouldClose())
	{
		float dt = GetFrameTime();
		Vector2 mouse = GetMousePosition();

		// Select the bird
		if (!flying && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			if (CheckCollisionPointCircle(mouse, bird, config.birdRadius))
			{
				dragging = true;
			}
		}

		// Drag the bird
		if (dragging)
		{
			float dx = mouse.x - anchor.x;
			float dy = mouse.y - anchor.y;

			if (dx > 0)
				dx = 0;

			float distance = sqrtf(dx * dx + dy * dy);

			if (distance > config.maxPull)
			{
				dx = dx * config.maxPull / distance;
				dy = dy * config.maxPull / distance;
			}

			bird.x = anchor.x + dx;
			bird.y = anchor.y + dy;

			// Release the bird
			if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
			{
				dragging = false;

				if (dx != 0 || dy != 0)
				{
					velocity.x = -dx * config.launchStrength;
					velocity.y = -dy * config.launchStrength;

					flying = true;
					shotTime = 0;
				}
				else
				{
					bird = anchor;
				}
			}
		}

		// Bird flight
		if (flying)
		{
			shotTime += dt;

			velocity.y += config.gravity * dt;

			bird.x += velocity.x * dt;
			bird.y += velocity.y * dt;

			if (bird.y + config.birdRadius >= 390 ||
				bird.x > 800 || bird.x < 0 ||
				bird.y < 0 ||
				shotTime >= config.shotTimeout)
			{
				flying = false;
				bird = anchor;
				velocity = { 0, 0 };
				shotTime = 0;
			}
		}

		// Temporary reset for testing
		if (IsKeyPressed(KEY_R))
		{
			bird = anchor;
			velocity = { 0, 0 };
			dragging = false;
			flying = false;
			shotTime = 0;
		}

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
		DrawLineEx(Vector2{ 130, 390 },
			Vector2{ 130, 320 }, 12, brown);

		DrawLineEx(Vector2{ 130, 320 },
			Vector2{ 105, 285 }, 10, brown);

		DrawLineEx(Vector2{ 130, 320 },
			Vector2{ 155, 285 }, 10, brown);

		// Elastic band
		if (!flying)
		{
			DrawLineV(Vector2{ 105, 285 }, bird, cream);
			DrawLineV(bird, Vector2{ 155, 285 }, cream);
		}
		else
		{
			DrawLine(105, 285, 155, 285, cream);
		}

		// Bird
		DrawCircleV(bird, config.birdRadius, pink);

		DrawCircleV(
			Vector2{ bird.x + 8, bird.y - 6 },
			6, WHITE);

		DrawCircleV(
			Vector2{ bird.x + 10, bird.y - 6 },
			3, navy);

		// Beak
		DrawTriangle(
			Vector2{ bird.x + 20, bird.y - 2 },
			Vector2{ bird.x + 20, bird.y + 10 },
			Vector2{ bird.x + 33, bird.y + 4 },
			brown
		);

		// Title and controls
		DrawText("Crazy Bird Challenge", 20, 20, 22, cream);

		DrawText("Drag and release to launch | R: Reset",
			20, 410, 18, cream);

		EndDrawing();
	}

	CloseWindow();
	return 0;
}