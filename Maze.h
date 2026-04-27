#pragma once
#include "Cell.h"
#include <vector>
#include <stack>
#include <random>
#include <algorithm>
#include "raylib.h"

class Maze
{
	std::vector<Cell> m_cells;
	int m_width, m_height;

public:
	void Generate(int w, int h)
	{
		m_width = w;
		m_height = h;

		m_cells.resize(w * h);						// Setting up the grid
		for (int y = 0; y < h; y++)					// create a list off cells
			for (int x = 0; x < w; x++)				// all with 4 walls closed
				m_cells[y * w + x] = { x, y };		// like a grid of rooms

		std::stack<Cell*> stack;					// The "explorer" which will find the way
		Cell* current = &Start();					// trough the maze and mark rooms
		current->visited = true;					// that he has visited
			stack.push(current);					// he pushes the first cell to the stack to start the process, (check Start() for info)

		std::mt19937 rng(std::random_device{}());	// Random number generator

		while (!stack.empty())						// While there are still cells to explore
		{
			current = stack.top();					// get the current cell from the top of the stack
			auto neighbours = GetUnvisitedNeighbours(*current); // any unvisited cells nearby?
			if (!neighbours.empty())							// if yes, then go there
			{
				std::uniform_int_distribution<int> dist(0, neighbours.size() - 1); // picks a random nearby cell to go to
				Cell* next = neighbours[dist(rng)];									// 
				CarvePassage(*current, *next);
				next->visited = true;
				stack.push(next);
			}
			else                                    // if no unvisited cells nearby, then backtrack
			{                                       // to the last cell that has unvisited neighbours and try again
				stack.pop();                        // it "pops" back the current cell from the stack and goes back.
			}
		}
		for (Cell& cell : m_cells)                  // after the generation, we reset the path flags so we can use them for pathfinding visualization.
		{
			cell.visited = false;
			cell.path = false;
		}
	}


	Cell& GetCell(int x, int y)
	{
		return m_cells[y * m_width + x];
	}

	std::vector<Cell*>GetNeighbours(const Cell& cell)
	{
		std::vector<Cell*> neighbours;

		if (cell.y > 0 && !cell.walls[North]) // NORTH
			neighbours.push_back(&GetCell(cell.x, cell.y - 1));
		if (cell.x < m_width - 1 && !cell.walls[East]) // EAST
			neighbours.push_back(&GetCell(cell.x + 1, cell.y));
		if (cell.y < m_height - 1 && !cell.walls[South]) // SOUTH
			neighbours.push_back(&GetCell(cell.x, cell.y + 1));
		if (cell.x > 0 && !cell.walls[West]) // WEST
			neighbours.push_back(&GetCell(cell.x - 1, cell.y));

		return neighbours;
	}

	std::vector<Cell*>GetUnvisitedNeighbours(const Cell& cell)
	{
		std::vector<Cell*> neighbours;

		if (cell.y > 0 && !GetCell(cell.x, cell.y - 1).visited) // NORTH
			neighbours.push_back(&GetCell(cell.x, cell.y - 1));
		if (cell.x < m_width -1 && !GetCell(cell.x +1, cell.y).visited) // EAST
			neighbours.push_back(&GetCell(cell.x + 1, cell.y));
		if (cell.y < m_height - 1 && !GetCell(cell.x, cell.y + 1).visited) // SOUTH
			neighbours.push_back(&GetCell(cell.x, cell.y + 1));
		if (cell.x > 0 && !GetCell(cell.x - 1, cell.y).visited) // WEST
			neighbours.push_back(&GetCell(cell.x - 1, cell.y));

		return neighbours;
	}

	Cell& Start()				// This is where the explorer starts
	{							// On the top left corner of the maze
		return GetCell(0, 0);	
	}
	Cell& Goal()				// This is where the explorer aims to reach
	{							// On the center of the maze
		return GetCell(m_width / 2, m_height / 2);
	}


	void CarvePassage(Cell& from, Cell& to)
	{
		int dx = to.x - from.x;
		int dy = to.y - from.y;

		if (dx == 1)
		{
			from.walls[East] = false;
			to.walls[West] = false;
		}
		else if (dx == -1)
		{
			from.walls[West] = false;
			to.walls[East] = false;
		}
		else if (dy == 1)
		{
			from.walls[South] = false;
			to.walls[North] = false;
		}
		else if (dy == -1)
		{
			from.walls[North] = false;
			to.walls[South] = false;
		}
	}

	int GetWidth() const { return m_width; }

	int GetHeight() const { return m_height; }

	void Draw(int screenWidth, int screenHeight)
	{
		int cellW = (float)screenWidth / m_width;
		int cellH = (float)screenHeight / m_height;

		for (Cell& cell : m_cells)
		{
			float x = cell.x * cellW;
			float y = cell.y * cellH;

			// cell background color, based on state
			if (cell.path)
				DrawRectangle(x, y, cellW, cellH, GREEN);
			else if (cell.visited)
				DrawRectangle(x, y, cellW, cellH, BLUE);
			else 
				DrawRectangle(x, y, cellW, cellH, BLACK);

			// walls of the cell
			if (cell.walls[North]) DrawLineEx({ x, y }, { x + cellW, y }, 2, WHITE);
			if (cell.walls[East])  DrawLineEx({ x + cellW, y }, { x + cellW, y + cellH }, 2, WHITE);
			if (cell.walls[South]) DrawLineEx({ x, y + cellH }, { x + cellW, y + cellH }, 2, WHITE);
			if (cell.walls[West])  DrawLineEx({ x, y }, { x, y + cellH }, 2, WHITE);

		}

		// draw start and goal cells
		Cell& start = Start();
		Cell& goal = Goal();

		float sx = start.x * cellW;
		float sy = start.y * cellH;
		DrawRectangle(sx, sy, cellW, cellH, YELLOW);

		float gx = goal.x * cellW;
		float gy = goal.y * cellH;
		DrawRectangle(gx, gy, cellW, cellH, RED);
	}


};