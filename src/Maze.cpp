#include "Maze.h"

Maze::Maze()
{
    initializeWalls();
    loadTestMaze();
}

Cell& Maze::getCell(int row, int column)
{
    return cells[row][column];
}

const Cell& Maze::getCell(int row, int column) const
{
    return cells[row][column];
}

void Maze::initializeWalls()
{
    // Left and Right boundaries
    for(int row = 0; row < 16; row++)
    {
        cells[row][0].westWall = true;
        cells[row][15].eastWall = true;
    }

    // Top and Bottom boundaries
    for(int column = 0; column < 16; column++)
    {
        cells[0][column].northWall = true;
        cells[15][column].southWall = true;
    }
}

void Maze::addWall(int row, int column, Direction direction)
{
    switch(direction)
    {
        case Direction::North:

            cells[row][column].northWall = true;

            if(row > 0)
            {
                cells[row - 1][column].southWall = true;
            }

            break;

        case Direction::East:

            cells[row][column].eastWall = true;

            if(column < 15)
            {
                cells[row][column + 1].westWall = true;
            }

            break;

        case Direction::South:

            cells[row][column].southWall = true;

            if(row < 15)
            {
                cells[row + 1][column].northWall = true;
            }

            break;

        case Direction::West:

            cells[row][column].westWall = true;

            if(column > 0)
            {
                cells[row][column - 1].eastWall = true;
            }

            break;
    }
}

void Maze::loadTestMaze()
{
    // Horizontal wall
    addWall(5, 5, Direction::North);
    addWall(5, 6, Direction::North);
    addWall(5, 7, Direction::North);

    // Vertical wall
    addWall(3, 8, Direction::West);
    addWall(4, 8, Direction::West);
    addWall(5, 8, Direction::West);

    // Another horizontal wall
    addWall(10, 3, Direction::North);
    addWall(10, 4, Direction::North);
    addWall(10, 5, Direction::North);

    // Another vertical wall
    addWall(8, 11, Direction::West);
    addWall(9, 11, Direction::West);
    addWall(10, 11, Direction::West);
}