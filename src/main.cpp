#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>

#include "Robot.h"
#include "Simulator.h"
#include "Direction.h"


void setStartPosition(Robot& robot)
{
    robot.mouse.row = 15;
    robot.mouse.column = 0;
    robot.mouse.direction = Direction::North;
}


int getVisitedCount(const Robot& robot)
{
    int count = 0;

    for(int row = 0; row < 16; row++)
    {
        for(int column = 0; column < 16; column++)
        {
            if(robot.maze.getCell(row, column).visited)
            {
                count++;
            }
        }
    }

    return count;
}


std::string getDirectionName(Direction direction)
{
    switch(direction)
    {
        case Direction::North:
            return "North";

        case Direction::East:
            return "East";

        case Direction::South:
            return "South";

        case Direction::West:
            return "West";
    }

    return "North";
}


int main(int argc, char* argv[])
{
    Simulator simulator;

    Robot robot;


    // Default maze.

    std::string mazeFile =
        "mazes/jc93.txt";


    // Use maze supplied from terminal.

    if(argc >= 2)
    {
        mazeFile = argv[1];
    }


    // Load selected competition maze.

    robot.maze.loadFromFile(mazeFile);


    // Set robot at competition starting position.

    setStartPosition(robot);


    // Reset counters.

    robot.moveCount = 0;
    robot.turnCount = 0;

    robot.path.clear();


    // Record starting cell.

    robot.path.push_back({
        robot.mouse.row,
        robot.mouse.column
    });


    std::cout << std::endl;

    std::cout << "========================================"
              << std::endl;

    std::cout << "          MICROMOUSE SIMULATOR"
              << std::endl;

    std::cout << "========================================"
              << std::endl;

    std::cout << "Maze: "
              << mazeFile
              << std::endl;

    std::cout << "Start: "
              << robot.mouse.row
              << ", "
              << robot.mouse.column
              << std::endl;

    std::cout << "Direction: "
              << getDirectionName(
                    robot.mouse.direction
                 )
              << std::endl;

    std::cout << std::endl;


    int step = 0;


    auto startTime =
        std::chrono::steady_clock::now();


    while(true)
    {
        // Check whether the robot has reached the goal.

        if(robot.atGoal())
        {
            auto endTime =
                std::chrono::steady_clock::now();


            long long elapsed =
                std::chrono::duration_cast<
                    std::chrono::milliseconds
                >(endTime - startTime).count();


            std::cout << std::endl;

            std::cout << "========================================"
                      << std::endl;

            std::cout << "             GOAL REACHED!"
                      << std::endl;

            std::cout << "========================================"
                      << std::endl;


            std::cout << "Final position: "
                      << robot.mouse.row
                      << ", "
                      << robot.mouse.column
                      << std::endl;


            std::cout << "Total moves: "
                      << robot.moveCount
                      << std::endl;


            std::cout << "Total turns: "
                      << robot.turnCount
                      << std::endl;


            std::cout << "Unique cells visited: "
                      << getVisitedCount(robot)
                      << std::endl;


            std::cout << "Time: "
                      << elapsed
                      << " ms"
                      << std::endl;


            std::cout << "Path length: "
                      << robot.path.size()
                      << std::endl;


            break;
        }


        // Discover walls.

        simulator.updateRobotWalls(robot);


        // Recalculate Flood Fill.

        robot.maze.floodFill();


        // Execute one movement.

        robot.moveUsingFloodFill();


        step++;


        // Show current state.

        std::cout << "Step: "
                  << step
                  << " | Position: "
                  << robot.mouse.row
                  << ", "
                  << robot.mouse.column
                  << " | Direction: "
                  << getDirectionName(
                        robot.mouse.direction
                     )
                  << " | Moves: "
                  << robot.moveCount
                  << " | Turns: "
                  << robot.turnCount
                  << std::endl;


        // Slow down simulation.

        std::this_thread::sleep_for(
            std::chrono::milliseconds(150)
        );


        // Safety limit.

        if(step >= 1000)
        {
            std::cout << std::endl;

            std::cout << "ERROR: Simulation exceeded "
                      << "1000 steps."
                      << std::endl;

            break;
        }
    }


    return 0;
}