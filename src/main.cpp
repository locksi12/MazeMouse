#include <iostream>
#include <thread>
#include <chrono>
#include "Robot.h"
#include "Simulator.h"

int main()
{
    Robot robot;
    Simulator simulator;

    for(int step = 0; step < 100; step++)
    {
        // Clear terminal
        std::cout << "\033[2J\033[H";

        std::cout << "========================================" << std::endl;
        std::cout << "          MICROMOUSE SIMULATOR          " << std::endl;
        std::cout << "========================================" << std::endl;

        std::cout << "Step: "
                  << step
                  << std::endl;

        std::cout << "Position: "
                  << robot.mouse.row
                  << ", "
                  << robot.mouse.column
                  << std::endl;

        std::cout << "Direction: ";

        switch(robot.mouse.direction)
        {
            case Direction::North:
                std::cout << "North";
                break;

            case Direction::East:
                std::cout << "East";
                break;

            case Direction::South:
                std::cout << "South";
                break;

            case Direction::West:
                std::cout << "West";
                break;
        }

        std::cout << std::endl;

        std::cout << "Moves: "
                  << robot.moveCount
                  << std::endl;

        std::cout << "Turns: "
                  << robot.turnCount
                  << std::endl;

        std::cout << std::endl;

        // Draw current state
        simulator.draw(robot);

        // Check goal
        if(robot.atGoal())
        {
            std::cout << std::endl;
            std::cout << "========================================" << std::endl;
            std::cout << "             GOAL REACHED!              " << std::endl;
            std::cout << "========================================" << std::endl;

            int visitedCount = 0;

            for(int row = 0; row < 16; row++)
            {
                for(int column = 0; column < 16; column++)
                {
                    if(robot.maze.getCell(row, column).visited)
                    {
                        visitedCount++;
                    }
                }
            }

            std::cout << "Total moves: "
                      << robot.moveCount
                      << std::endl;

            std::cout << "Total turns: "
                      << robot.turnCount
                      << std::endl;

            std::cout << "Unique cells visited: "
                      << visitedCount
                      << std::endl;

            break;
        }

        // Discover walls
        simulator.updateRobotWalls(robot);

        // Recalculate flood values
        robot.maze.floodFill();

        // Move robot
        robot.moveUsingFloodFill();

        // Animation speed
        std::this_thread::sleep_for(
            std::chrono::milliseconds(50)
        );
    }

    return 0;
}