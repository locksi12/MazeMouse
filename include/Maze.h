#pragma once

#include "Cell.h"
#include "Direction.h"
#include "Position.h"
#include <queue>

class Maze
{
public:
    Maze();

    Cell cells[16][16];

    Cell& getCell(int row, int column);

    const Cell& getCell(int row, int column) const;

    void initializeWalls();

    void addWall(int row, int column, Direction direction);

    void loadTestMaze();

    void initializeFloodValues();

    void floodFill();

    void loadCompetitionMaze();

    void removeWall(int row, int column, Direction direction);
};