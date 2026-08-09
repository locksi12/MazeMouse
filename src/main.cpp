#include <iostream>

#include "Robot.h"

int main()
{
    Robot robot;

    robot.maze.floodFill();

    for(int row = 5; row <= 10; row++)
    {
        for(int column = 5; column <= 10; column++)
        {
            std::cout << robot.maze.getCell(row, column).floodValue
                      << "\t";
        }

        std::cout << std::endl;
    }

    return 0;
}