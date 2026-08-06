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
    else if(mouse.direction == Direction::South)
    {
        return maze.getCell(mouse.row, mouse.column).eastWall;
    }
    else
    {
        return maze.getCell(mouse.row, mouse.column).southWall;
    }
    
}

bool Robot :: wallOnRight() 
{
    if(mouse.direction == Direction::North)
    {
        return maze.getCell(mouse.row, mouse.column).eastWall;
    }
    else if(mouse.direction ==Direction::East)
    {
        return maze.getCell(mouse.row, mouse.column).southWall;
    }
    else if(mouse.direction == Direction::South)
    {
        return maze.getCell(mouse.row, mouse.column).westWall;
    }
    else
    {
        return maze.getCell(mouse.row, mouse.column).northWall;
    }
    
}

bool Robot :: wallBehind() 
{
    if(mouse.direction == Direction::North)
    {
        return maze.getCell(mouse.row, mouse.column).southWall;
    }
    else if(mouse.direction ==Direction::East)
    {
        return maze.getCell(mouse.row, mouse.column).westWall;
    }
    else if(mouse.direction == Direction::South)
    {
        return maze.getCell(mouse.row, mouse.column).northWall;
    }
    else
    {
        return maze.getCell(mouse.row, mouse.column).eastWall;
    }
    
}

bool Robot::visitedOnLeft()
{
    if(mouse.direction == Direction::North)
    { 
        return maze.getCell(mouse.row, mouse.column - 1).visited;
    }
    else if(mouse.direction == Direction::East)
    { 
        return maze.getCell(mouse.row -1, mouse.column).visited;
    }
    else if(mouse.direction == Direction::South)
    {
        return maze.getCell(mouse.row,mouse.column +1).visited;
    }
    else
    {
        return maze.getCell(mouse.row +1, mouse.column).visited;
    }
}