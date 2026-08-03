#include "Maze.h"

Cell& Maze::getCell(int row, int column)
{
    return cells[row][column];
}