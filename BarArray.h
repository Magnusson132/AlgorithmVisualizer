#include "raylib.h"
#include <vector>
#include <algorithm>
#include <random>

enum class BarState
{
    Default,
    Comparing,
    Swapping,
    Sorted
};

class BarArray
{
public:
	std::vector<int>      values;
	std::vector<BarState> states;

    BarArray(int n)
    {
        values.resize(n);
		states.resize(n, BarState::Default);

        for (int i = 0; i < n; i++)
            values[i] = (i + 1) * 5;
        Shuffle();
		
    }

    void Shuffle()
    {
        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(values.begin(), values.end(), g);
	}

    void Swap(int i, int j)
    {
        std::swap(values[i], values[j]);
	}

    void SetState(int i, BarState s) 
	{
		states[i] = s;
	}

    void ResetStates()
    {
        std::fill(states.begin(), states.end(), BarState::Default);
	}

    void Draw(int screenWidth, int screenHeight)
    {
        int n = values.size();
        float barWidth = (float)screenWidth / n;
        for (int i = 0; i < n; i++)
        {
            Color color;
            switch (states[i])
            {
                case BarState::Default:   color = GRAY; break;
                case BarState::Comparing: color = YELLOW; break;
                case BarState::Swapping:  color = RED; break;
                case BarState::Sorted:    color = GREEN; break;
            }
            DrawRectangle(i * barWidth, screenHeight - values[i], barWidth - 1, values[i], color);
        }
	}

};