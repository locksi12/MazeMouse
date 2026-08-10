#pragma once

#include <vector>

#include "Maze.h"
#include "Mouse.h"

class Robot
{
public:

    Maze maze;
    Mouse mouse;

    int moveCount = 0;
    int turnCount = 0;

    struct PathPosition
    {
        int row;
        int column;
    };

    std::vector<PathPosition> path;

    Direction bestDirection();

    void think();

    void moveUsingFloodFill();

    void updateWalls();

    bool atGoal();

    bool wallInFront();

    bool wallOnLeft();

    bool wallOnRight();

    bool wallBehind();

    bool visitedOnLeft();

    bool visitedOnRight();

    bool visitedInFront();

    bool visitedBehind();
};