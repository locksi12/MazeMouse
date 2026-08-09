#pragma once

class Cell
{
public:
    bool northWall = false;
    bool eastWall = false;
    bool southWall = false;
    bool westWall = false;

    bool visited = false;

    int floodValue = 255;
};