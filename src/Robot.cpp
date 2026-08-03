#include <iostream>

#include "Robot.h"


bool Robot::wallInFront()
{
    if(mouse.direction == Direction::North)
    {
        return maze.getCell(mouse.row, mouse.column).northWall;
    }
    else if(mouse.direction == Direction::East)
    {
        return maze.getCell(mouse.row, mouse.column).eastWall;
    }
    else if(mouse.direction == Direction::South)
    {
        return maze.getCell(mouse.row, mouse.column).southWall;
    }
    else
    {
        return maze.getCell(mouse.row, mouse.column).westWall;
    }
}



void Robot::think()
{
    if(wallInFront())
    {
        std::cout << "Wall detected.\n";

        mouse.turnRight();
    }
    else
    {
        mouse.moveForward();
    }
}