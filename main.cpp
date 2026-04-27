#include "raylib.h"
#include "SceneManager.h"
#include "Maze.h"
#include "DFSSearcher.h"
#include "BFSSearcher.h"
#include <algorithm>
#include <iostream>
#include <cmath>

int main()
{
	InitWindow(800, 800, "Sorting Visualizer");
	SetTargetFPS(60);

	SceneManager sortVisualizer(60);
	Maze maze;
	maze.Generate(42, 42);

	BFSSearcher bfs;
	bfs.Init(maze);

	DFSSearcher dfs;
	dfs.Init(maze);

	bool showMaze = false; // showing maze or sorting
	bool useBFS = true;

	int speed = 0;
	int frameCounter = 0;

	while (!WindowShouldClose())
	{
		if (IsKeyPressed(KEY_M))
			showMaze = !showMaze;

		if (showMaze)
		{
			if (IsKeyPressed(KEY_R))
			{
				maze.Generate(42, 42);
				bfs.Init(maze);
				dfs.Init(maze);
			}
			if (IsKeyPressed(KEY_TAB))
			{
				useBFS = !useBFS;
				maze.Generate(42, 42);
				bfs.Init(maze);
				dfs.Init(maze);
			}
			if (useBFS && !bfs.IsDone())
				bfs.Step(maze);
			else if (!useBFS && !dfs.IsDone())
				dfs.Step(maze);
		}

		else
		{
			if (IsKeyPressed(KEY_E))
				sortVisualizer.NextScene();
			if (IsKeyPressed(KEY_R))
				sortVisualizer.Reset();
			if (IsKeyPressed(KEY_UP))
				speed++;
			if (IsKeyPressed(KEY_DOWN))
				speed--;
			if (IsKeyPressed(KEY_Q))
				break;

			speed = std::clamp(speed, -3, 5);
			frameCounter++;
			if (speed >= 0 || frameCounter >= (1 << -speed))
			{
				int steps = speed > 0 ? (1 << speed) : 1;
				for (int i = 0; i < steps; i++)
					sortVisualizer.Update();
				frameCounter = 0;
			}
		}

		BeginDrawing();
		ClearBackground({ 10, 10, 10, 255 });
		if (showMaze)
		{
			maze.Draw(800, 800);
			DrawRectangle(0, GetScreenHeight() - 80, GetScreenWidth(), 80, { 0, 0, 0, 180 });

			DrawText("TAB = switch algorithm   M = back to sorting   R = new maze", 11, GetScreenHeight() - 79, 26, MAROON);
			DrawText("TAB = switch algorithm   M = back to sorting   R = new maze", 10, GetScreenHeight() - 80, 26, RED);
			DrawRectangle(0, GetScreenHeight() - 40, GetScreenWidth(), 40, { 0, 0, 0, 180 });

			DrawText(useBFS ? "BFS" : "DFS", GetScreenWidth() - 89, GetScreenHeight() - 29, 20, BLACK);
			DrawText(useBFS ? "BFS" : "DFS", GetScreenWidth() - 90, GetScreenHeight() - 30, 20, YELLOW);
		}
		else
		{
			sortVisualizer.Draw();
			DrawText("Press E = Change Sort", 10, 40, 20, WHITE);
			DrawText("Press E = Change Sort", 11, 41, 20, GRAY);

			DrawText("Press UP / DOWN to change speed", 10, 70, 20, WHITE);
			DrawText("Press UP / DOWN to change speed", 11, 71, 20, GRAY);

			DrawText("Press M = maze visualizer", 10, 100, 20, WHITE);
			DrawText("Press M = maze visualizer", 11, 101, 20, GRAY);
		}
		EndDrawing();
	}

	CloseWindow();
	return 0;
}