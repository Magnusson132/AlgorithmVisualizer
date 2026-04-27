#pragma once
#include "SortScene.h"

class BubbleSortScene : public SortScene
{
public:
	BubbleSortScene(int n) : SortScene(n) {}

	std::string GetName() override { return "Bubble Sort"; }

	void Update() override
	{
		if (sorted) return;
		bars.ResetStates();

		if (j < bars.values.size() - i - 1)
		{
			bars.SetState(j, BarState::Comparing);
			bars.SetState(j + 1, BarState::Comparing);
			if (bars.values[j] > bars.values[j + 1])
			{
				bars.Swap(j, j + 1);
				swaps++;
				comparisons++;
				bars.SetState(j, BarState::Swapping);
				bars.SetState(j + 1, BarState::Swapping);
			}
			else
			{
				comparisons++;
			}
			j++;
		}
		else
		{
			bars.SetState(bars.values.size() - i - 1, BarState::Sorted);
			i++;
			j = 0;
			if (i >= bars.values.size() - 1)
			{
				sorted = true;
				for (int k = 0; k < bars.values.size(); k++)
					bars.SetState(k, BarState::Sorted);
			}
		}
	}

	void Draw() override
	{
		bars.Draw(GetScreenWidth(), GetScreenHeight());
		DrawText(GetName().c_str(), 10, 10, 20, WHITE);
		DrawText(GetName().c_str(), 11, 11, 20, GRAY);
		if (sorted)
		{
			DrawText(TextFormat("Comparisons: %i", comparisons), GetScreenWidth() / 2, 90, 20, GREEN);
			DrawText(TextFormat("Swaps: %i", swaps), GetScreenWidth() / 2, 110, 20, GREEN);
		}
	}
};