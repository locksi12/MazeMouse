#include "Maze.h"
#include "Position.h"
#include <queue>

Maze::Maze()
{
    initializeWalls();
    loadTestMaze();
    initializeFloodValues();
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

void Maze::initializeFloodValues()
{
    for(int row = 0; row < 16; row++)
    {
        for(int column = 0; column < 16; column++)
        {
            cells[row][column].floodValue = 255;
        }
    }

    cells[7][7].floodValue = 0;
    cells[7][8].floodValue = 0;
    cells[8][7].floodValue = 0;
    cells[8][8].floodValue = 0;
}

void Maze::floodFill()
{
    std::queue<Position> queue;

    queue.push({7, 7});
    queue.push({7, 8});
    queue.push({8, 7});
    queue.push({8, 8});

    while(!queue.empty())
    {
        Position current = queue.front();
        queue.pop();

        int newValue =
            cells[current.row][current.column].floodValue + 1;

        // North
        if(current.row > 0)
        {
            if(!cells[current.row][current.column].northWall &&
               cells[current.row - 1][current.column].floodValue == 255)
            {
                cells[current.row - 1][current.column].floodValue = newValue;

                queue.push({
                    current.row - 1,
                    current.column
                });
            }
        }

        // East
        if(current.column < 15)
        {
            if(!cells[current.row][current.column].eastWall &&
               cells[current.row][current.column + 1].floodValue == 255)
            {
                cells[current.row][current.column + 1].floodValue = newValue;

                queue.push({
                    current.row,
                    current.column + 1
                });
            }
        }

        // South
        if(current.row < 15)
        {
            if(!cells[current.row][current.column].southWall &&
               cells[current.row + 1][current.column].floodValue == 255)
            {
                cells[current.row + 1][current.column].floodValue = newValue;

                queue.push({
                    current.row + 1,
                    current.column
                });
            }
        }

        // West
        if(current.column > 0)
        {
            if(!cells[current.row][current.column].westWall &&
               cells[current.row][current.column - 1].floodValue == 255)
            {
                cells[current.row][current.column - 1].floodValue = newValue;

                queue.push({
                    current.row,
                    current.column - 1
                });
            }
        }
    }
}