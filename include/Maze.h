#pragma once

#include "Cell.h"

class Maze
{
public:
    Cell cells[16][16];

    Cell& getCell(int row, int column);
};