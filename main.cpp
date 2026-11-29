#include "raylib.h"
#include <cmath>

const Color night = { 35,53,80,255 };
const Color cream = { 255,241,215,255 };
const Color pink = { 235,179,195,255 };
const Color lavender = { 185,177,220,255 };
const Color brown = { 205,164,120,255 };
const Color ground = { 76,101,135,255 };

struct GameConfig {
	float gravity = 400.0f;
	float launchStrength = 8.0f;
	float maxPull = 100.0f;
	float birdRadius = 16.0f;
	int attemptCount = 3;
	float shotTimeout = 5.0f;
};

class GameObject {
public:
	virtual void Draw() = 0;
	virtual void Reset() = 0;
	virtual bool IsActive() = 0;
	virtual bool CheckHit(Vector2 position, float radius) { return false; }
	virtual int Hit() { return 0; }
	virtual bool IsTarget() { return false; }
	virtual ~GameObject() {}
};

class Bird : public GameObject {
private:
	Vector2 position, velocity, startPosition;
	float radius;
public:
	Bird(Vector2 start, float size) {
		startPosition = position = start;
		velocity = { 0,0 };
		radius = size;
	}
	void SetPosition(Vector2 p) { position = p; }
	Vector2 GetPosition() { return position; }
	float GetRadius() { return radius; }
	bool IsActive() override { return true; }
	void Launch(Vector2 v) { velocity = v; }
	void Boost() {
		velocity.x *= 1.5f;
	}
	void Update(float dt, float gravity) {
		velocity.y += gravity * dt;
		position.x += velocity.x * dt;
		position.y += velocity.y * dt;
	}
	void Reset() override { position = startPosition; velocity = { 0,0 }; }
	void Draw() override {
		DrawCircleV(position, radius, cream);
		DrawCircle((int)position.x - 5, (int)position.y + 3, 8, lavender);
		DrawCircle((int)position.x + 6, (int)position.y - 4, 3, night);
		DrawTriangle({ position.x + 13,position.y - 3 }, { position.x + 13,position.y + 5 }, { position.x + 23,position.y + 1 }, brown);
		DrawCircle((int)position.x + 7, (int)position.y + 5, 3, pink);
	}
};

class Block : public GameObject {
private:
	Rectangle bounds;
	bool active;
public:
	Block(Rectangle r) { bounds = r; active = true; }
	bool IsActive() override { return active; }
	bool CheckHit(Vector2 p, float r) override { return active && CheckCollisionCircleRec(p, r, bounds); }
	int Hit() override { if (!active) return 0; active = false; return 10; }
	void Reset() override { active = true; }
	void Draw() override {
		if (!active) return;
		DrawRectangleRec(bounds, brown);
		DrawRectangleLinesEx(bounds, 2, cream);
		DrawLine((int)bounds.x + 5, (int)bounds.y + 5, (int)(bounds.x + bounds.width - 5), (int)(bounds.y + bounds.height - 5), cream);
	}
};

class Target : public GameObject {
private:
	Vector2 position;
	float radius;
	bool active;
public:
	Target(Vector2 p, float r) { position = p; radius = r; active = true; }
	bool IsActive() override { return active; }
	bool IsTarget() override { return true; }
	bool CheckHit(Vector2 p, float r) override { return active && CheckCollisionCircles(p, r, position, radius); }
	int Hit() override { if (!active) return 0; active = false; return 100; }
	void Reset() override { active = true; }
	void Draw() override {
		if (!active) return;
		DrawCircleV(position, radius, pink);
		DrawCircle((int)position.x - 9, (int)position.y - 5, 4, night);
		DrawCircle((int)position.x + 9, (int)position.y - 5, 4, night);
		DrawEllipse((int)position.x, (int)position.y + 7, 9, 5, cream);
	}
};

class Slingshot {
private:
	Vector2 anchor = { 140,290 };
	Vector2 mouseOffset = { 0,0 };
	bool dragging = false;
public:
	Vector2 GetAnchor() { return anchor; }
	void Reset() { dragging = false; mouseOffset = { 0,0 }; }
	Vector2 GetLaunchVelocity(Bird& bird, const GameConfig& config) {
		Vector2 p = bird.GetPosition();
		return { (anchor.x - p.x) * config.launchStrength,(anchor.y - p.y) * config.launchStrength };
	}
	bool Update(Bird& bird, const GameConfig& config) {
		Vector2 mouse = GetMousePosition();
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointCircle(mouse, bird.GetPosition(), bird.GetRadius())) {
			dragging = true;
			mouseOffset = { mouse.x - bird.GetPosition().x,mouse.y - bird.GetPosition().y };
		}
		if (dragging && (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonReleased(MOUSE_BUTTON_LEFT))) {
			float dx = mouse.x - mouseOffset.x - anchor.x;
			float dy = mouse.y - mouseOffset.y - anchor.y;
			if (dx > 0) dx = 0;
			float distance = std::sqrt(dx * dx + dy * dy);
			if (distance > config.maxPull) { dx = dx / distance * config.maxPull; dy = dy / distance * config.maxPull; }
			if (anchor.y + dy > 390 - bird.GetRadius()) dy = 390 - bird.GetRadius() - anchor.y;
			bird.SetPosition({ anchor.x + dx,anchor.y + dy });
		}
		if (dragging && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
			dragging = false;
			Vector2 v = GetLaunchVelocity(bird, config);
			if (v.x != 0 || v.y != 0) { bird.Launch(v); return true; }
			bird.Reset();
		}
		return false;
	}
	void Draw(Bird& bird) {
		DrawLineEx({ 140,390 }, { 140,310 }, 12, brown);
		DrawLineEx({ 140,310 }, { 115,280 }, 9, brown);
		DrawLineEx({ 140,310 }, { 165,280 }, 9, brown);
		if (dragging) {
			DrawLineEx({ 115,280 }, bird.GetPosition(), 4, cream);
			DrawLineEx({ 165,280 }, bird.GetPosition(), 4, cream);
		}
	}
};

class Level {
private:
	GameObject* objects[8];
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;
public:
	Level() {
		objects[0] = new Block({ 340,350,45,40 });
		objects[1] = new Block({ 435,340,45,50 });
		objects[2] = new Block({ 530,350,45,40 });
		objects[3] = new Block({ 625,340,45,50 });
		objects[4] = new Block({ 720,350,45,40 });
		objects[5] = new Target({ 390,215 }, 30);
		objects[6] = new Target({ 540,250 }, 30);
		objects[7] = new Target({ 690,285 }, 30);
	}
	int CheckCollision(Bird& bird) {
		for (int i = 0;i < 8;i++)
			if (objects[i]->IsActive() && objects[i]->CheckHit(bird.GetPosition(), bird.GetRadius())) return objects[i]->Hit();
		return 0;
	}
	int TargetsLeft() {
		int count = 0;
		for (int i = 0;i < 8;i++) if (objects[i]->IsTarget() && objects[i]->IsActive()) count++;
		return count;
	}
	void Reset() { for (int i = 0;i < 8;i++) objects[i]->Reset(); }
	void Draw() { for (int i = 0;i < 8;i++) objects[i]->Draw(); }
	~Level() { for (int i = 0;i < 8;i++) { delete objects[i]; objects[i] = nullptr; } }
};

enum GameState { TITLE, AIMING, FLYING, PAUSED, WON, LOST };

class Game {
private:
	GameConfig config;
	Slingshot slingshot;
	Bird bird;
	Level level;
	GameState state, previousState;
	int score, attempts;
	float shotTime;
	bool boostAvailable;
	void CenterText(const char* text, int y, int size, Color color) {
		DrawText(text, (800 - MeasureText(text, size)) / 2, y, size, color);
	}
	bool OutsidePlayArea(Vector2 p, float r) {
		return p.y + r >= 390 || p.x + r < 0 || p.x - r>800 || p.y + r < 0;
	}
	void EndShot() {
		if (level.TargetsLeft() == 0) state = WON;
		else if (attempts == 0) state = LOST;
		else { bird.Reset(); slingshot.Reset(); shotTime = 0; state = AIMING; }
	}
	void DrawBackground() {
		ClearBackground(night);
		DrawCircle(690, 105, 34, cream); DrawCircle(705, 94, 30, night);
		DrawCircle(65, 90, 2, cream); DrawCircle(175, 140, 3, cream);
		DrawCircle(270, 85, 2, cream); DrawCircle(350, 160, 2, cream);
		DrawCircle(470, 100, 3, cream); DrawCircle(570, 155, 2, cream);
		DrawCircle(760, 190, 2, cream); DrawCircle(310, 240, 2, cream);
		DrawCircle(90, 205, 2, cream);
		DrawRectangle(0, 390, 800, 60, ground); DrawLine(0, 390, 800, 390, cream);
	}
public:
	Game() :bird(slingshot.GetAnchor(), config.birdRadius) { Reset(); }
	void Reset() {
		score = 0; attempts = config.attemptCount; shotTime = 0; boostAvailable = true;
		bird.Reset(); slingshot.Reset(); level.Reset();
		state = TITLE; previousState = AIMING;
	}
	void Update() {
		float dt = GetFrameTime();
		if (dt > 0.05f) dt = 0.05f;
		if (IsKeyPressed(KEY_R)) { Reset(); return; }
		if (state == TITLE) { if (IsKeyPressed(KEY_ENTER)) state = AIMING; return; }
		if (IsKeyPressed(KEY_P)) {
			if (state == PAUSED) { state = previousState; return; }
			if (state == AIMING || state == FLYING) {
				previousState = state;
				if (state == AIMING) { bird.Reset(); slingshot.Reset(); }
				state = PAUSED; return;
			}
		}
		if (state == PAUSED || state == WON || state == LOST) return;
		if (state == AIMING) {
			if (slingshot.Update(bird, config)) { attempts--; shotTime = 0; state = FLYING; }
		}
		else if (state == FLYING) {
			if (IsKeyPressed(KEY_SPACE) && boostAvailable) {
				bird.Boost();
				boostAvailable = false;
			}
			int steps = (int)std::ceil(dt * 240.0f);
			if (steps < 1) steps = 1;
			float step = dt / steps;
			for (int i = 0;i < steps;i++) {
				bird.Update(step, config.gravity); shotTime += step;
				int points = level.CheckCollision(bird);
				if (points > 0) { score += points; EndShot(); break; }
				if (OutsidePlayArea(bird.GetPosition(), bird.GetRadius()) || shotTime >= config.shotTimeout) { EndShot(); break; }
			}
		}
	}
	void Draw() {
		DrawBackground();
		if (state == TITLE) {
			CenterText("Crazy Bird Challenge", 130, 36, cream);
			CenterText("A little adventure under the stars", 180, 19, lavender);
			CenterText("Destroy all three targets", 225, 22, pink);
			CenterText("Drag the bird backwards and release", 260, 18, cream);
			CenterText("Press ENTER to start", 315, 24, cream);
			CenterText("ESC to quit", 350, 17, lavender); return;
		}
		DrawText("Crazy Bird Challenge", 20, 12, 24, cream);
		DrawText(TextFormat("Score: %i", score), 20, 45, 19, cream);
		DrawText(TextFormat("Attempts: %i", attempts), 275, 45, 19, cream);
		DrawText(TextFormat("Targets left: %i", level.TargetsLeft()), 545, 45, 19, cream);
		if (boostAvailable) {
			DrawText("Boost: SPACE (Ready)", 20, 75, 18, lavender);
		}
		else {
			DrawText("Boost: Used", 20, 75, 18, pink);
		}
		slingshot.Draw(bird); level.Draw();
		if (state == AIMING || state == FLYING || state == PAUSED) { GameObject* object = &bird; object->Draw(); }
		CenterText("Drag and release | P: Pause | R: Reset | ESC: Quit", 410, 17, cream);
		if (state == PAUSED) {
			DrawRectangle(0, 0, 800, 450, Fade(night, 0.85f));
			CenterText("Paused", 175, 40, cream); CenterText("Press P to continue", 235, 22, lavender);
		}
		if (state == WON || state == LOST) {
			DrawRectangle(0, 0, 800, 450, Fade(night, 0.90f));
			if (state == WON) { CenterText("You Win!", 145, 44, cream); CenterText("All targets destroyed!", 205, 24, pink); }
			else { CenterText("Game Over", 145, 44, pink); CenterText("No attempts remaining", 205, 24, cream); }
			CenterText(TextFormat("Final score: %i", score), 245, 22, cream);
			CenterText("Press R to return to title", 310, 20, lavender);
		}
	}
};

int main() {
	InitWindow(800, 450, "Crazy Bird Challenge");
	SetTargetFPS(60);
	{
		Game game;
		while (!WindowShouldClose()) {
			game.Update();
			BeginDrawing();
			game.Draw();
			EndDrawing();
		}
	}
	CloseWindow();
	return 0;
}