#pragma once

#include "Maze.h"
#include "Mouse.h"

class Robot
{
public:


    Maze maze;

    Mouse mouse;

    int moveCount = 0;
    int turnCount = 0;

    Direction bestDirection();

    void think();

    bool wallInFront();
     
    bool wallOnLeft();

    bool wallOnRight();

    bool wallBehind();

    bool visitedOnLeft();
     
    bool visitedOnRight();

    bool visitedInFront();

    bool visitedBehind();

    void moveUsingFloodFill();

    void updateWalls();

    bool atGoal();
};