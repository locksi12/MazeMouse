#pragma once

#include "Robot.h"
#include "Maze.h"

class Simulator
{
public:

    Maze actualMaze;

    Simulator();

    void draw(const Robot& robot);

    void updateRobotWalls(Robot& robot);
};