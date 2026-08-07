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
    // Try Left
    if(!wallOnLeft() && !visitedOnLeft())
    {
        mouse.turnLeft();
        mouse.moveForward();
    }

    // Try Front
    else if(!wallInFront() && !visitedInFront())
    {
        mouse.moveForward();
    }

    // Try Right
    else if(!wallOnRight() && !visitedOnRight())
    {
        mouse.turnRight();
        mouse.moveForward();
    }

    // Otherwise go back
    else
    {
        mouse.turnAround();

        if(!wallInFront())
        {
            mouse.moveForward();
        }
    }

    // Mark current cell as visited
    maze.getCell(mouse.row, mouse.column).visited = true;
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

bool Robot::visitedOnRight(){
    if(mouse.direction == Direction::North)
    {
        return maze.getCell(mouse.row, mouse.column +1).visited;
    }
    else if(mouse.direction == Direction::East)
    {
        return maze.getCell(mouse.row +1, mouse.column).visited;
    }
    else if(mouse.direction == Direction::South)
    {
        return maze.getCell(mouse.row, mouse.column -1).visited;
    }
    else 
    {
        return maze.getCell(mouse.row -1, mouse.column).visited;
    }
}

bool Robot::visitedBehind(){
    if(mouse.direction ==Direction::North)
    {
        return maze.getCell(mouse.row +1, mouse.column).visited;
    }
    else if (mouse.direction == Direction::East)
    {
        return maze.getCell(mouse.row, mouse.column -1).visited;
    }
    else if(mouse.direction == Direction::South)
    {
        return maze.getCell(mouse.row -1,mouse.column).visited;
    }
    else {
        return maze.getCell(mouse.row, mouse.column +1).visited;
    }
}

bool Robot::visitedInFront(){
    if (mouse.direction == Direction::North)
    {
        return maze.getCell(mouse.row -1,mouse.column).visited;
    }
    else if (mouse.direction == Direction::East){
        return maze.getCell(mouse.row,mouse.column+1).visited;
    }
    else if(mouse.direction == Direction::South)
    {
        return maze.getCell(mouse.row +1, mouse.column).visited;
    }
    else {
        return maze.getCell(mouse.row, mouse.column-1).visited;
    }

}