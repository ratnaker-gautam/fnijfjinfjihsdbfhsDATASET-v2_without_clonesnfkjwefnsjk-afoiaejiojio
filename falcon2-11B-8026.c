//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DEG2RAD 0.01745329252
#define RAD2DEG 57.295779513082320876798155

typedef struct
{
    int x;
    int y;
    int z;
} position_t;

typedef struct
{
    float roll;
    float pitch;
    float yaw;
} orientation_t;

position_t robot_position;
orientation_t robot_orientation;

void move_forward(float distance)
{
    int x = distance * cos(robot_orientation.yaw);
    int y = distance * sin(robot_orientation.yaw);

    robot_position.x += x;
    robot_position.y += y;
}

void turn_left(float angle)
{
    float yaw_new = robot_orientation.yaw - angle;

    if (yaw_new < 0)
    {
        yaw_new += 2 * M_PI;
    }

    if (yaw_new > 2 * M_PI)
    {
        yaw_new -= 2 * M_PI;
    }

    robot_orientation.yaw = yaw_new;
}

void turn_right(float angle)
{
    float yaw_new = robot_orientation.yaw + angle;

    if (yaw_new < 0)
    {
        yaw_new += 2 * M_PI;
    }

    if (yaw_new > 2 * M_PI)
    {
        yaw_new -= 2 * M_PI;
    }

    robot_orientation.yaw = yaw_new;
}

void move_backward(float distance)
{
    int x = -distance * cos(robot_orientation.yaw);
    int y = -distance * sin(robot_orientation.yaw);

    robot_position.x -= x;
    robot_position.y -= y;
}

void rotate_left(float angle)
{
    float yaw_new = robot_orientation.yaw - angle * RAD2DEG;

    if (yaw_new < 0)
    {
        yaw_new += 2 * M_PI;
    }

    if (yaw_new > 2 * M_PI)
    {
        yaw_new -= 2 * M_PI;
    }

    robot_orientation.yaw = yaw_new;
}

void rotate_right(float angle)
{
    float yaw_new = robot_orientation.yaw + angle * RAD2DEG;

    if (yaw_new < 0)
    {
        yaw_new += 2 * M_PI;
    }

    if (yaw_new > 2 * M_PI)
    {
        yaw_new -= 2 * M_PI;
    }

    robot_orientation.yaw = yaw_new;
}

int main()
{
    robot_position.x = 0;
    robot_position.y = 0;
    robot_orientation.yaw = 0;

    // Move forward
    move_forward(1.0);
    printf("Robot moved forward by 1.0\n");

    // Turn left
    turn_left(45.0);
    printf("Robot turned left by 45.0 degrees\n");

    // Move backward
    move_backward(1.0);
    printf("Robot moved backward by 1.0\n");

    // Turn right
    turn_right(45.0);
    printf("Robot turned right by 45.0 degrees\n");

    // Rotate left
    rotate_left(90.0);
    printf("Robot rotated left by 90.0 degrees\n");

    // Move forward
    move_forward(1.0);
    printf("Robot moved forward by 1.0\n");

    // Rotate right
    rotate_right(90.0);
    printf("Robot rotated right by 90.0 degrees\n");

    return 0;
}