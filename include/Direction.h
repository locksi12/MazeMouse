#pragma once

#include <string>

enum class Direction
{
    North,
    East,
    South,
    West
};

std::string toString(Direction direction);

Direction turnLeft(Direction direction);

Direction turnRight(Direction direction);

Direction opposite(Direction direction);