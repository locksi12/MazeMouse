#pragma once

#include "Maze.h"
#include "Mouse.h"

class Robot
{
public:

    Maze maze;

    Mouse mouse;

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
};