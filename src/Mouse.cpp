#include "Mouse.h"

void Mouse::moveForward()
{
    if(direction == Direction::North)
    {
        row--;
    }
    else if(direction == Direction::East)
    {
        column++;
    }
    else if(direction == Direction::South)
    {
        row++;
    }
    else if(direction == Direction::West)
    {
        column--;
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