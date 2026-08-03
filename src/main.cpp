#include "Robot.h"
#include "Simulator.h"

int main()
{
    Robot robot;
    Simulator simulator;

    robot.mouse.row = 5;
    robot.mouse.column = 8;
    robot.mouse.direction = Direction::East;

    simulator.draw(robot);

    return 0;
}