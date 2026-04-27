#pragma once

enum Direction 
{ 
	 North = 0,
	 East = 1,
	 South = 2,
	 West = 3 
};

struct Cell
{
	int x = 0;
	int y = 0;
	bool walls[4] = { true, true, true, true }; // All walls closed by default
	bool visited = false;
	bool path = false;

	bool operator==(const Cell& other) const
	{
		return x == other.x && y == other.y;
	}
};

inline int CellKey(const Cell& cell, int width)
{
	return cell.y * width + cell.x;
}

