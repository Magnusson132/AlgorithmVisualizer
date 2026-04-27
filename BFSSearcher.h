#pragma once
#include "Maze.h"
#include <vector>
#include <string>
#include <queue>
#include "Searcher.h"

class BFSSearcher : public Searcher
{
public:

	void Init(Maze& maze) override
	{
		while (!m_frontier.empty()) m_frontier.pop();
		m_camefrom.assign(maze.GetWidth() * maze.GetHeight(), nullptr);
		m_visited.clear();
		m_path.clear();
		m_done = false;
		m_found = false;


		Cell* start = &maze.Start();
		start->visited = true;
		m_frontier.push(start);
		m_camefrom[CellKey(*start, maze.GetWidth())] = start;
	}

	std::vector<Cell*> GetVisited()  override { return m_visited; }
	std::vector<Cell*> GetFrontier() override { return {}; }
	std::vector<Cell*> GetPath()     override { return m_path; }

	bool Step(Maze& maze) override
	{
		if (m_frontier.empty())
		{
			m_done = true;
			return false;
		}
		Cell* current = m_frontier.front();
		m_frontier.pop();
		m_visited.push_back(current);
		if (*current == maze.Goal())
		{
			m_found = true;
			m_done = true;
			for (Cell* c = current; c != &maze.Start(); c = m_camefrom[CellKey(*c, maze.GetWidth())])
				m_path.push_back(c);
			std::reverse(m_path.begin(), m_path.end());
			maze.Start().path = true;
			maze.Goal().path = true;

			for (Cell* c : m_path)
				c->path = true;

			return false;
		}
		for (Cell* neighbour : maze.GetNeighbours(*current))
		{
			if (!neighbour->visited)
			{
				neighbour->visited = true;
				m_frontier.push(neighbour);
				m_camefrom[CellKey(*neighbour, maze.GetWidth())] = current;
			}
		}
		return true;
	}
	std::string GetName() override { return "BFS"; }


private:
	std::queue<Cell*> m_frontier;

	std::vector<Cell*> m_camefrom;
	std::vector<Cell*> m_visited;
	std::vector<Cell*> m_path;

};


