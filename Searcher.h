#pragma once
#include "Maze.h"
#include <vector>
#include <string>

class Searcher
{
public:
	virtual void Init(Maze& maze) = 0;
	virtual bool Step(Maze& maze) = 0;			  // True = Still searching, false means that it is not going anywhere

	virtual std::string GetName() = 0;

	virtual std::vector<Cell*> GetVisited() = 0;  // }theese
	virtual std::vector<Cell*> GetFrontier() = 0; // |will be used for
	virtual std::vector<Cell*> GetPath() = 0;	  // }visualization

	bool IsDone() const { return m_done; }
	bool IsFound() const { return m_found; }

	virtual ~Searcher() {}

protected:
	bool m_done = false;
	bool m_found = false;	
};