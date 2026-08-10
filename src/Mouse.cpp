#include "Mouse.h"

void Mouse::moveForward()
{
    if(direction == Direction::North)
    {
        if(row > 0)
        {
            row--;
        }
    }
    else if(direction == Direction::East)
    {
        if(column < 15)
        {
            column++;
        }
    }
    else if(direction == Direction::South)
    {
        if(row < 15)
        {
            row++;
        }
    }
    else if(direction == Direction::West)
    {
        if(column > 0)
        {
            column--;
        }
    }
}

void Mouse::turnRight()
{
    direction = ::turnRight(direction);
}

void Mouse::turnLeft()
{
    direction = ::turnLeft(direction);
}

void Mouse::turnAround()
{
    direction = ::opposite(direction);
}