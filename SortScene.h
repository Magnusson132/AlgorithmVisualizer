#pragma once
#include "BarArray.h"
#include <string>

class SortScene
{
public:
	BarArray bars;
	int i, j;
	bool sorted;

	int comparisons = 0;
	int swaps = 0;

	SortScene(int n) : bars(n), i(0), j(0), sorted(false) {}

	virtual void Update() = 0;
	virtual void Draw() = 0;

	virtual std::string GetName() = 0;

	virtual void Reset()
	{
		bars.Shuffle();
		bars.ResetStates();
		i = 0;
		j = 0;
		sorted = false;
		comparisons = 0;
		swaps = 0;
	}

	virtual ~SortScene() {}
};