#include <iostream>

#include "Robot.h"

void Robot::think()
{
    if(maze.getCell(mouse.row, mouse.column).northWall)
    {
        std::cout << "Wall detected.\n";

        mouse.turnRight();
    }
    else
    {
        mouse.moveForward();
    }
}