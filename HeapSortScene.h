#pragma once
#include "SortScene.h"

class HeapSortScene : public SortScene
{
	bool heapBuilt = false;
	int  heapSize;

public:
	HeapSortScene(int n) : SortScene(n), heapSize(n) 
	{
		i = n / 2 - 1;
	}

	std::string GetName() override { return "Heap Sort"; }

	void SiftDown(int index)
	{
		int largest = index;
		int left = 2 * index + 1;
		int right = 2 * index + 2;

		if (left < heapSize && bars.values[left] > bars.values[largest])
			largest = left;
		if (right < heapSize && bars.values[right] > bars.values[largest])
			largest = right;

		if (largest != index)
		{
			bars.Swap(index, largest);
			bars.SetState(index, BarState::Swapping);
			bars.SetState(largest, BarState::Swapping);
			SiftDown(largest);
		}
	}

	void Update() override
	{
		if (sorted) return;
		bars.ResetStates();

		if (!heapBuilt)
		{
			if (i >= 0)
			{
				SiftDown(i);
				i--;
			}
			else
			{
				heapBuilt = true;
				i = heapSize - 1;
			}
		}

		else
		{
			if (i > 0)
			{
				bars.Swap(0, i);
				bars.SetState(i, BarState::Sorted);
				heapSize--;
				SiftDown(0);
				i--;
				swaps++;
				comparisons += 2 * (int)std::floor(std::log2(heapSize)); // upper bound on comparisons in sift-down
			}
			else
			{
				bars.SetState(0, BarState::Sorted);
				sorted = true;
			}
		}
	}

	void Reset() override
	{
		SortScene::Reset();
		heapBuilt = false;
		heapSize = bars.values.size();
		i = heapSize / 2 - 1;
	}

	void Draw() override
	{
		bars.Draw(GetScreenWidth(), GetScreenHeight());
		DrawText(GetName().c_str(), 10, 10, 20, WHITE);
		if (sorted)
		{
			DrawText(TextFormat("Comparisons: %i", comparisons), GetScreenWidth()/2, 90, 20, GREEN);
			DrawText(TextFormat("Swaps: %i", swaps), GetScreenWidth()/2, 110, 20, GREEN);
		}

	}
};