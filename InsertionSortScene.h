#pragma once
#include "SortScene.h"

class InsertionSortScene : public SortScene
{
public:
	InsertionSortScene(int n) : SortScene(n) 
	{
		i = 1;
		j = 1;
	}

	std::string GetName() override { return "Insertion Sort"; }
	
	void Update() override
	{
		if (sorted) return;
		bars.ResetStates();
		if (j > 0 && bars.values[j] < bars.values[j - 1])
		{
			bars.SetState(j, BarState::Comparing);
			bars.SetState(j - 1, BarState::Comparing);
			bars.Swap(j, j - 1);
			j--;
			swaps++;
			comparisons++;
		}
		else
		{
			i++;
			j = i;

			if (i >= bars.values.size())
				{
				sorted = true;
				for (int k = 0; k < bars.values.size(); k++)
					bars.SetState(k, BarState::Sorted);
			}
			else
				{
				bars.SetState(i, BarState::Comparing);
				bars.SetState(i - 1, BarState::Comparing);
			}
		}
	}

	void Draw() override
	{
		bars.Draw(GetScreenWidth(), GetScreenHeight());
		DrawText(GetName().c_str(), 10, 10, 20, WHITE);
		if (sorted)
		{
			DrawText(TextFormat("Comparisons: %i", comparisons), GetScreenWidth() / 2, 90, 20, GREEN);
			DrawText(TextFormat("Swaps: %i", swaps), GetScreenWidth() / 2, 110, 20, GREEN);
		}
	}
};

