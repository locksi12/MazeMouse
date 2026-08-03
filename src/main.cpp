#include <iostream>

#include "Robot.h"

int main()
{
    Robot robot;

    robot.mouse.row = 5;
    robot.mouse.column = 8;

    robot.mouse.direction = Direction::North;

    robot.maze.getCell(5,8).northWall = true;

    std::cout << "Before\n";

    std::cout << "Direction : "
              << toString(robot.mouse.direction)
              << std::endl;

    robot.think();

    std::cout << "\nAfter\n";

    std::cout << "Direction : "
              << toString(robot.mouse.direction)
              << std::endl;

    return 0;
}