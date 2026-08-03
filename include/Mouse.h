#pragma once

#include "Direction.h"

class Mouse
{
public:

    int row = 0;
    int column = 0;

    Direction direction = Direction::North;

    void moveForward();

    void turnRight();

    void turnLeft();

    void turnAround();
 
};