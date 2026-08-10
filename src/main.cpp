#include <iostream>

#include "Robot.h"
#include "Simulator.h"

int main()
{
    Robot robot;
    Simulator simulator;

    for(int step = 0; step < 100; step++)
    {
        std::cout << "\n========================================" << std::endl;
        std::cout << "Step: " << step << std::endl;

        std::cout << "Position: "
                  << robot.mouse.row << ", "
                  << robot.mouse.column << std::endl;

        if(robot.atGoal())
{
    std::cout << "GOAL REACHED!" << std::endl;

    std::cout << "Total moves: "
              << robot.moveCount
              << std::endl;

    std::cout << "Total turns: "
              << robot.turnCount
              << std::endl;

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

    std::cout << "Unique cells visited: "
              << visitedCount
              << std::endl;

    simulator.draw(robot);

    break;
}

        // Discover walls at current position
        simulator.updateRobotWalls(robot);

        // Recalculate flood values
        robot.maze.floodFill();

        // Decide where to go
        Direction best = robot.bestDirection();

        std::cout << "Best direction: ";

        switch(best)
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

        // Move one cell
        robot.moveUsingFloodFill();

        // Draw the known maze
        simulator.draw(robot);
    }

    return 0;
}