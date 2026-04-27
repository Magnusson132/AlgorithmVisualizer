#pragma once
#include <vector>
#include "BubbleSortScene.h"
#include "HeapSortScene.h"
#include "InsertionSortScene.h"

class SceneManager
{
	std::vector<SortScene*> scenes;
	int currentIndex = 0;

public:
	SceneManager(int n)
	{
		scenes.push_back(new BubbleSortScene(n));
		scenes.push_back(new HeapSortScene(n));
		scenes.push_back(new InsertionSortScene(n));
	}

	void Update() 
	{
		scenes[currentIndex]->Update();
	}

	void Reset()
	{
		scenes[currentIndex]->Reset();
	}

	void NextScene()
	{
		currentIndex = (currentIndex + 1) % scenes.size();
		scenes[currentIndex]->Reset();
	}

	void Draw()
	{
		scenes[currentIndex]->Draw();
	}
};