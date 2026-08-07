#pragma once

#include "Maze.h"
#include "Mouse.h"

class Robot
{
public:

    Maze maze;

    Mouse mouse;

    void think();

    bool wallInFront();
     
    bool wallOnLeft();

    bool wallOnRight();

    bool wallBehind();

    bool visitedOnLeft();
     
    bool visitedOnRight();

    bool visitedInFront();

    bool visitedBehind();
};