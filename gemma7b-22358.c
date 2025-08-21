//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROBOT_MOVEMENT_DISTANCE 50

typedef struct Robot
{
    int x;
    int y;
    int direction;
} Robot;

void moveRobot(Robot *robot)
{
    switch (robot->direction)
    {
        case 0:
            robot->x++;
            break;
        case 1:
            robot->y++;
            break;
        case 2:
            robot->x--;
            break;
        case 3:
            robot->y--;
            break;
    }

    if (robot->x > MAX_ROBOT_MOVEMENT_DISTANCE || robot->x < 0)
    {
        robot->direction = (robot->direction + 1) % 4;
    }

    if (robot->y > MAX_ROBOT_MOVEMENT_DISTANCE || robot->y < 0)
    {
        robot->direction = (robot->direction + 1) % 4;
    }
}

int main()
{
    Robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.direction = 0;

    for (int i = 0; i < 1000; i++)
    {
        moveRobot(&robot);
    }

    return 0;
}