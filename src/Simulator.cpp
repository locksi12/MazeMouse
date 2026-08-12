#include <iostream>

#include "Simulator.h"


bool isPathCell(
    const Robot& robot,
    int row,
    int column
)
{
    for(const auto& position : robot.path)
    {
        if(position.row == row &&
           position.column == column)
        {
            return true;
        }
    }

    return false;
}


Simulator::Simulator()
{
    actualMaze.loadFromFile("mazes/jc93.txt");
}

void Simulator::draw(const Robot& robot)
{
    for(int row = 0; row < 16; row++)
    {
        // Top wall
        for(int column = 0; column < 16; column++)
        {
            std::cout << "+";

            if(robot.maze.getCell(row, column).northWall)
            {
                std::cout << "---";
            }
            else
            {
                std::cout << "   ";
            }
        }

        std::cout << "+" << std::endl;


        // Cell contents and vertical walls
        for(int column = 0; column < 16; column++)
        {
            if(robot.maze.getCell(row, column).westWall)
            {
                std::cout << "|";
            }
            else
            {
                std::cout << " ";
            }


            // Current robot position
            if(robot.mouse.row == row &&
               robot.mouse.column == column)
            {
                switch(robot.mouse.direction)
                {
                    case Direction::North:
                        std::cout << " ^ ";
                        break;

                    case Direction::East:
                        std::cout << " > ";
                        break;

                    case Direction::South:
                        std::cout << " v ";
                        break;

                    case Direction::West:
                        std::cout << " < ";
                        break;
                }
            }

            // Robot's actual path
            else if(isPathCell(robot, row, column))
            {
                std::cout << " * ";
            }

            // Visited cell
            else if(robot.maze.getCell(row, column).visited)
            {
                std::cout << " . ";
            }

            // Unknown / untouched cell
            else
            {
                std::cout << "   ";
            }
        }


        // Right boundary
        std::cout << "|";
        std::cout << std::endl;
    }


    // Bottom wall
    for(int column = 0; column < 16; column++)
    {
        std::cout << "+";

        if(robot.maze.getCell(15, column).southWall)
        {
            std::cout << "---";
        }
        else
        {
            std::cout << "   ";
        }
    }

    std::cout << "+" << std::endl;
}


void Simulator::updateRobotWalls(Robot& robot)
{
    int row = robot.mouse.row;
    int column = robot.mouse.column;


    if(actualMaze.getCell(row, column).northWall)
    {
        robot.maze.addWall(
            row,
            column,
            Direction::North
        );
    }


    if(actualMaze.getCell(row, column).eastWall)
    {
        robot.maze.addWall(
            row,
            column,
            Direction::East
        );
    }


    if(actualMaze.getCell(row, column).southWall)
    {
        robot.maze.addWall(
            row,
            column,
            Direction::South
        );
    }


    if(actualMaze.getCell(row, column).westWall)
    {
        robot.maze.addWall(
            row,
            column,
            Direction::West
        );
    }
}