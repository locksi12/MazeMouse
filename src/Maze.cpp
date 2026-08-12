#include "Maze.h"
#include "Position.h"

#include <fstream>
#include <iostream>
#include <queue>
#include <random>
#include <vector>
#include <algorithm>
#include <string>


Maze::Maze()
{
    initializeWalls();
   //loadTestMaze();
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
    // Reset flood values
    for(int row = 0; row < 16; row++)
    {
        for(int column = 0; column < 16; column++)
        {
            cells[row][column].floodValue = 255;
        }
    }

    // Goal cells
    cells[7][7].floodValue = 0;
    cells[7][8].floodValue = 0;
    cells[8][7].floodValue = 0;
    cells[8][8].floodValue = 0;

    std::queue<Position> queue;

    // Add goal cells to queue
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

void Maze::loadCompetitionMaze()
{
    // Start with every internal wall present.
    // Boundary walls are already created by initializeWalls().

    for(int row = 0; row < 16; row++)
    {
        for(int column = 0; column < 16; column++)
        {
            if(column < 15)
            {
                cells[row][column].eastWall = true;
                cells[row][column + 1].westWall = true;
            }

            if(row < 15)
            {
                cells[row][column].southWall = true;
                cells[row + 1][column].northWall = true;
            }
        }
    }

    // Track visited cells during maze generation.
    bool visited[16][16] = {};

    // Fixed seed for repeatable testing.
    std::mt19937 generator(42);

    struct Position
    {
        int row;
        int column;
    };

    std::vector<Position> stack;

    // Start at the mouse starting position.
    stack.push_back({0, 0});
    visited[0][0] = true;

    while(!stack.empty())
    {
        Position current = stack.back();

        std::vector<Position> neighbors;

        // North
        if(current.row > 0 &&
           !visited[current.row - 1][current.column])
        {
            neighbors.push_back({
                current.row - 1,
                current.column
            });
        }

        // East
        if(current.column < 15 &&
           !visited[current.row][current.column + 1])
        {
            neighbors.push_back({
                current.row,
                current.column + 1
            });
        }

        // South
        if(current.row < 15 &&
           !visited[current.row + 1][current.column])
        {
            neighbors.push_back({
                current.row + 1,
                current.column
            });
        }

        // West
        if(current.column > 0 &&
           !visited[current.row][current.column - 1])
        {
            neighbors.push_back({
                current.row,
                current.column - 1
            });
        }

        // Dead end
        if(neighbors.empty())
        {
            stack.pop_back();
            continue;
        }

        // Pick a random unvisited neighbor.
        std::shuffle(
            neighbors.begin(),
            neighbors.end(),
            generator
        );

        Position next = neighbors[0];

        // Remove the wall between current and next.
        if(next.row == current.row - 1)
        {
            cells[current.row][current.column].northWall = false;
            cells[next.row][next.column].southWall = false;
        }
        else if(next.column == current.column + 1)
        {
            cells[current.row][current.column].eastWall = false;
            cells[next.row][next.column].westWall = false;
        }
        else if(next.row == current.row + 1)
        {
            cells[current.row][current.column].southWall = false;
            cells[next.row][next.column].northWall = false;
        }
        else if(next.column == current.column - 1)
        {
            cells[current.row][current.column].westWall = false;
            cells[next.row][next.column].eastWall = false;
        }

        visited[next.row][next.column] = true;
        stack.push_back(next);
    }

    // Open the four center cells into one goal area.
    // Goal cells:
    //
    // (7,7) (7,8)
    // (8,7) (8,8)

    cells[7][7].eastWall = false;
    cells[7][8].westWall = false;

    cells[8][7].eastWall = false;
    cells[8][8].westWall = false;

    cells[7][7].southWall = false;
    cells[8][7].northWall = false;

    cells[7][8].southWall = false;
    cells[8][8].northWall = false;

        // Create loops and alternative routes

    removeWall(3, 3, Direction::East);

    removeWall(5, 9, Direction::South);

    removeWall(8, 6, Direction::East);

    removeWall(10, 10, Direction::South);

    removeWall(12, 5, Direction::East);
}

void Maze::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);

    if(!file.is_open())
    {
        std::cerr << "ERROR: Could not open maze file: "
                  << filename
                  << std::endl;

        return;
    }

    std::vector<std::string> lines;
    std::string line;

    while(std::getline(file, line))
    {
        lines.push_back(line);
    }

    file.close();

    // A 16x16 ASCII maze must contain 33 lines.
    if(lines.size() < 33)
    {
        std::cerr << "ERROR: Invalid maze file. Expected 33 lines."
                  << std::endl;

        return;
    }

    // Clear all walls first.
    for(int row = 0; row < 16; row++)
    {
        for(int column = 0; column < 16; column++)
        {
            cells[row][column].northWall = false;
            cells[row][column].eastWall = false;
            cells[row][column].southWall = false;
            cells[row][column].westWall = false;
        }
    }

    // Read the ASCII maze.
    //
    // Horizontal wall:
    // row = 2 * mazeRow
    //
    // Vertical wall:
    // row = 2 * mazeRow + 1

    for(int row = 0; row < 16; row++)
    {
        for(int column = 0; column < 16; column++)
        {
            int horizontalTop = 2 * row;
            int verticalLine = 2 * row + 1;
            int horizontalBottom = 2 * row + 2;

            int horizontalPosition = 4 * column + 1;
            int westPosition = 4 * column;
            int eastPosition = 4 * column + 4;

            // NORTH WALL

            if(horizontalTop < static_cast<int>(lines.size()) &&
               horizontalPosition < static_cast<int>(lines[horizontalTop].size()))
            {
                if(lines[horizontalTop][horizontalPosition] == '-')
                {
                    cells[row][column].northWall = true;
                }
            }

            // SOUTH WALL

            if(horizontalBottom < static_cast<int>(lines.size()) &&
               horizontalPosition < static_cast<int>(lines[horizontalBottom].size()))
            {
                if(lines[horizontalBottom][horizontalPosition] == '-')
                {
                    cells[row][column].southWall = true;
                }
            }

            // WEST WALL

            if(verticalLine < static_cast<int>(lines.size()) &&
               westPosition < static_cast<int>(lines[verticalLine].size()))
            {
                if(lines[verticalLine][westPosition] == '|')
                {
                    cells[row][column].westWall = true;
                }
            }

            // EAST WALL

            if(verticalLine < static_cast<int>(lines.size()) &&
               eastPosition < static_cast<int>(lines[verticalLine].size()))
            {
                if(lines[verticalLine][eastPosition] == '|')
                {
                    cells[row][column].eastWall = true;
                }
            }
        }
    }

    // Make absolutely sure the outer boundary exists.

    for(int row = 0; row < 16; row++)
    {
        cells[row][0].westWall = true;
        cells[row][15].eastWall = true;
    }

    for(int column = 0; column < 16; column++)
    {
        cells[0][column].northWall = true;
        cells[15][column].southWall = true;
    }

    // Reset visited information.

    for(int row = 0; row < 16; row++)
    {
        for(int column = 0; column < 16; column++)
        {
            cells[row][column].visited = false;
        }
    }

    // Calculate flood values using the loaded maze.

    floodFill();

    std::cout << "Maze loaded successfully: "
              << filename
              << std::endl;
}





void Maze::removeWall(int row, int column, Direction direction)
{
    // Never remove a wall outside the maze boundary.

    if(row < 0 || row >= 16 ||
       column < 0 || column >= 16)
    {
        return;
    }

    switch(direction)
    {
        case Direction::North:

            if(row == 0)
                return;

            cells[row][column].northWall = false;
            cells[row - 1][column].southWall = false;

            break;


        case Direction::East:

            if(column == 15)
                return;

            cells[row][column].eastWall = false;
            cells[row][column + 1].westWall = false;

            break;


        case Direction::South:

            if(row == 15)
                return;

            cells[row][column].southWall = false;
            cells[row + 1][column].northWall = false;

            break;


        case Direction::West:

            if(column == 0)
                return;

            cells[row][column].westWall = false;
            cells[row][column - 1].eastWall = false;

            break;
    }
}