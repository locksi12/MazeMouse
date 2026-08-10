#include <iostream>

#include "Robot.h"

int main()
{
    Robot robot;

    robot.maze.floodFill();

    std::cout << "Before" << std::endl;

    std::cout << "Row: "
              << robot.mouse.row << std::endl;

    std::cout << "Column: "
              << robot.mouse.column << std::endl;

    std::cout << std::endl;

    robot.moveUsingFloodFill();

    std::cout << "After" << std::endl;

    std::cout << "Row: "
              << robot.mouse.row << std::endl;

    std::cout << "Column: "
              << robot.mouse.column << std::endl;

    return 0;
}