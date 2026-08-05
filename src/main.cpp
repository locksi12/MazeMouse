#include <iostream>
#include "Robot.h"
#include "Simulator.h"

int main()
{
    Robot robot;
    Simulator simulator;

    // Set robot starting position
    robot.mouse.row = 5;
    robot.mouse.column = 8;
    robot.mouse.direction = Direction::East;
    robot.maze.getCell(robot.mouse.row, robot.mouse.column).visited = true;

    // Debug: Check if the test maze was loaded
    std::cout << "North Wall (5,5): "
              << robot.maze.getCell(5,5).northWall
              << std::endl;

    std::cout << "North Wall (5,6): "
              << robot.maze.getCell(5,6).northWall
              << std::endl;

    std::cout << "West Wall (3,8): "
              << robot.maze.getCell(3,8).westWall
              << std::endl;

    std::cout << std::endl;

    // Draw the maze
    for(int i = 0; i < 10; i++)
    {
        robot.think();
        simulator.draw(robot);
        std::cout << std::endl;
    }
    return 0;
}