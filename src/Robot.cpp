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
Direction Robot::bestDirection()
{
    int currentValue =
        maze.getCell(mouse.row, mouse.column).floodValue;

    int bestValue = 255;
    Direction bestDirection = mouse.direction;
    bool bestVisited = true;

    // LEFT
    if(!wallOnLeft())
    {
        int row = mouse.row;
        int column = mouse.column;

        if(mouse.direction == Direction::North)
            column--;
        else if(mouse.direction == Direction::East)
            row--;
        else if(mouse.direction == Direction::South)
            column++;
        else
            row++;

        int value = maze.getCell(row, column).floodValue;
        bool visited = maze.getCell(row, column).visited;

        if(value < bestValue ||
           (value == bestValue && !visited && bestVisited))
        {
            bestValue = value;
            bestVisited = visited;

            if(mouse.direction == Direction::North)
                bestDirection = Direction::West;
            else if(mouse.direction == Direction::East)
                bestDirection = Direction::North;
            else if(mouse.direction == Direction::South)
                bestDirection = Direction::East;
            else
                bestDirection = Direction::South;
        }
    }

    // FRONT
    if(!wallInFront())
    {
        int row = mouse.row;
        int column = mouse.column;

        if(mouse.direction == Direction::North)
            row--;
        else if(mouse.direction == Direction::East)
            column++;
        else if(mouse.direction == Direction::South)
            row++;
        else
            column--;

        int value = maze.getCell(row, column).floodValue;
        bool visited = maze.getCell(row, column).visited;

        if(value < bestValue ||
           (value == bestValue && !visited && bestVisited))
        {
            bestValue = value;
            bestVisited = visited;
            bestDirection = mouse.direction;
        }
    }

    // RIGHT
    if(!wallOnRight())
    {
        int row = mouse.row;
        int column = mouse.column;

        if(mouse.direction == Direction::North)
            column++;
        else if(mouse.direction == Direction::East)
            row++;
        else if(mouse.direction == Direction::South)
            column--;
        else
            row--;

        int value = maze.getCell(row, column).floodValue;
        bool visited = maze.getCell(row, column).visited;

        if(value < bestValue ||
           (value == bestValue && !visited && bestVisited))
        {
            bestValue = value;
            bestVisited = visited;

            if(mouse.direction == Direction::North)
                bestDirection = Direction::East;
            else if(mouse.direction == Direction::East)
                bestDirection = Direction::South;
            else if(mouse.direction == Direction::South)
                bestDirection = Direction::West;
            else
                bestDirection = Direction::North;
        }
    }

    // BEHIND
    if(!wallBehind())
    {
        int row = mouse.row;
        int column = mouse.column;

        if(mouse.direction == Direction::North)
            row++;
        else if(mouse.direction == Direction::East)
            column--;
        else if(mouse.direction == Direction::South)
            row--;
        else
            column++;

        int value = maze.getCell(row, column).floodValue;
        bool visited = maze.getCell(row, column).visited;

        if(value < bestValue ||
           (value == bestValue && !visited && bestVisited))
        {
            bestValue = value;
            bestVisited = visited;

            if(mouse.direction == Direction::North)
                bestDirection = Direction::South;
            else if(mouse.direction == Direction::East)
                bestDirection = Direction::West;
            else if(mouse.direction == Direction::South)
                bestDirection = Direction::North;
            else
                bestDirection = Direction::East;
        }
    }

    return bestDirection;
}

void Robot::moveUsingFloodFill()
{
    Direction best = bestDirection();

    // Record current position before movement.
    if(path.empty() ||
       path.back().row != mouse.row ||
       path.back().column != mouse.column)
    {
        path.push_back({
            mouse.row,
            mouse.column
        });
    }

    // Mark current cell as visited.
    maze.getCell(mouse.row, mouse.column).visited = true;


    // Move straight.
    if(best == mouse.direction)
    {
        mouse.moveForward();

        moveCount++;
    }


    // Turn right.
    else if(
        (mouse.direction == Direction::North &&
         best == Direction::East) ||

        (mouse.direction == Direction::East &&
         best == Direction::South) ||

        (mouse.direction == Direction::South &&
         best == Direction::West) ||

        (mouse.direction == Direction::West &&
         best == Direction::North)
    )
    {
        mouse.turnRight();

        turnCount++;

        mouse.moveForward();

        moveCount++;
    }


    // Turn left.
    else if(
        (mouse.direction == Direction::North &&
         best == Direction::West) ||

        (mouse.direction == Direction::West &&
         best == Direction::South) ||

        (mouse.direction == Direction::South &&
         best == Direction::East) ||

        (mouse.direction == Direction::East &&
         best == Direction::North)
    )
    {
        mouse.turnLeft();

        turnCount++;

        mouse.moveForward();

        moveCount++;
    }


    // Turn around.
    else
    {
        mouse.turnAround();

        turnCount++;

        mouse.moveForward();

        moveCount++;
    }


    // Mark new cell as visited.
    maze.getCell(mouse.row, mouse.column).visited = true;


    // Record the new position.
    if(path.empty() ||
       path.back().row != mouse.row ||
       path.back().column != mouse.column)
    {
        path.push_back({
            mouse.row,
            mouse.column
        });
    }
}
void Robot::updateWalls()
{
    if(wallInFront())
    {
        if(mouse.direction == Direction::North)
            maze.addWall(mouse.row, mouse.column, Direction::North);

        else if(mouse.direction == Direction::East)
            maze.addWall(mouse.row, mouse.column, Direction::East);

        else if(mouse.direction == Direction::South)
            maze.addWall(mouse.row, mouse.column, Direction::South);

        else
            maze.addWall(mouse.row, mouse.column, Direction::West);
    }

    if(wallOnLeft())
    {
        if(mouse.direction == Direction::North)
            maze.addWall(mouse.row, mouse.column, Direction::West);

        else if(mouse.direction == Direction::East)
            maze.addWall(mouse.row, mouse.column, Direction::North);

        else if(mouse.direction == Direction::South)
            maze.addWall(mouse.row, mouse.column, Direction::East);

        else
            maze.addWall(mouse.row, mouse.column, Direction::South);
    }

    if(wallOnRight())
    {
        if(mouse.direction == Direction::North)
            maze.addWall(mouse.row, mouse.column, Direction::East);

        else if(mouse.direction == Direction::East)
            maze.addWall(mouse.row, mouse.column, Direction::South);

        else if(mouse.direction == Direction::South)
            maze.addWall(mouse.row, mouse.column, Direction::West);

        else
            maze.addWall(mouse.row, mouse.column, Direction::North);
    }

    if(wallBehind())
    {
        if(mouse.direction == Direction::North)
            maze.addWall(mouse.row, mouse.column, Direction::South);

        else if(mouse.direction == Direction::East)
            maze.addWall(mouse.row, mouse.column, Direction::West);

        else if(mouse.direction == Direction::South)
            maze.addWall(mouse.row, mouse.column, Direction::North);

        else
            maze.addWall(mouse.row, mouse.column, Direction::East);
    }
}

bool Robot::atGoal()
{
    if(mouse.row == 7 && mouse.column == 7)
        return true;

    if(mouse.row == 7 && mouse.column == 8)
        return true;

    if(mouse.row == 8 && mouse.column == 7)
        return true;

    if(mouse.row == 8 && mouse.column == 8)
        return true;

    return false;
}
