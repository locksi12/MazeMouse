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
    while(wallInFront())
    {
        mouse.turnRight();
    }

    mouse.moveForward();
    maze.getCell(mouse.row, mouse.column).visited = true;
}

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

bool Robot :: wallOnLeft() 
{
    if(mouse.direction == Direction::North)
    {
        return maze.getCell(mouse.row, mouse.column).westWall;
    }
    else if(mouse.direction ==Direction::East)
    {
        return maze.getCell(mouse.row, mouse.column).northWall;
    }
    else if(mouse.direction == Direction:: South)
    {
        return maze.getCell(mouse.row, mouse.column).eastWall;
    }
    else
    {
        return maze.getCell(mouse.row, mouse.column).southWall;
    }
    
}