#include <iostream>

#include "Simulator.h"

void Simulator::draw(const Robot& robot)
{
    for(int row = 0; row < 16; row++)
    {
        for(int column = 0; column < 16; column++)
        {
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
            else
            {
                std::cout << " . ";
            }
        }

        std::cout << std::endl;
    }
}