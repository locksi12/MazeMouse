#include <iostream>

#include "Simulator.h"

void Simulator::draw(const Robot& robot)
{
    for(int row = 0; row < 16; row++)
    {
        // Draw north walls
        for(int column = 0; column < 16; column++)
        {
            std::cout << "+";

            if(robot.maze.getCell(row, column).northWall)
                std::cout << "---";
            else
                std::cout << "   ";
        }

        std::cout << "+" << std::endl;

        // Draw west walls and cell contents
        for(int column = 0; column < 16; column++)
        {
            if(robot.maze.getCell(row, column).westWall)
                std::cout << "|";
            else
                std::cout << " ";

            // Draw robot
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
            // Draw visited cells
            else if(robot.maze.getCell(row, column).visited)
            {
                std::cout << " L ";
            }
            // Draw empty cells
            else
            {
                std::cout << "   ";
            }
        }

        // Draw right boundary
        if(robot.maze.getCell(row, 15).eastWall)
            std::cout << "|";
        else
            std::cout << " ";

        std::cout << std::endl;
    }

    // Draw bottom boundary
    for(int column = 0; column < 16; column++)
    {
        std::cout << "+";

        if(robot.maze.getCell(15, column).southWall)
            std::cout << "---";
        else
            std::cout << "   ";
    }

    std::cout << "+" << std::endl;
}