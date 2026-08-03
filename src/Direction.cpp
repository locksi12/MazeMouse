#include "Direction.h"

std::string toString(Direction direction)
{
    switch (direction)
    {
        case Direction::North:
            return "North";

        case Direction::East:
            return "East";

        case Direction::South:
            return "South";

        case Direction::West:
            return "West";
    }

    return "Unknown";
}

Direction turnLeft(Direction direction)
{
    switch (direction)
    {
        case Direction::North:
            return Direction::West;

        case Direction::West:
            return Direction::South;

        case Direction::South:
            return Direction::East;

        case Direction::East:
            return Direction::North;
    }

    return Direction::North;
}

Direction turnRight(Direction direction)
{
    switch (direction)
    {
        case Direction::North:
            return Direction::East;

        case Direction::East:
            return Direction::South;

        case Direction::South:
            return Direction::West;

        case Direction::West:
            return Direction::North;
    }

    return Direction::North;
}

Direction opposite(Direction direction)
{
    switch (direction)
    {
        case Direction::North:
            return Direction::South;

        case Direction::East:
            return Direction::West;

        case Direction::South:
            return Direction::North;

        case Direction::West:
            return Direction::East;
    }

    return Direction::North;
}