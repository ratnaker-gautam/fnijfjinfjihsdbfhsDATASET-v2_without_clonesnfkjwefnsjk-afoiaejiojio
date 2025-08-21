//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: shocked
#include <stdio.h>
#include <math.h>
#define PI 3.14159265
#define WALL_WIDTH 5.0
#define WALL_HEIGHT 5.0
#define FLOOR_WIDTH 10.0
#define FLOOR_HEIGHT 1.0
int main()
{
    double ball_x, ball_y, ball_x_velocity, ball_y_velocity, wall_x, wall_y, floor_x, floor_y;
    double ball_x_change, ball_y_change, wall_x_change, wall_y_change, floor_x_change, floor_y_change;
    double ball_x_position, ball_y_position, wall_x_position, wall_y_position, floor_x_position, floor_y_position;
    int count = 0;

    ball_x = 0.0;
    ball_y = 0.0;
    ball_x_velocity = 1.0;
    ball_y_velocity = 1.0;

    wall_x = WALL_WIDTH / 2.0;
    wall_y = WALL_HEIGHT / 2.0;
    floor_x = FLOOR_WIDTH / 2.0;
    floor_y = FLOOR_HEIGHT / 2.0;

    while (count < 1000)
    {
        ball_x_change = ball_x_velocity * sin(ball_y_velocity * PI / 180.0);
        ball_y_change = -ball_x_velocity * cos(ball_y_velocity * PI / 180.0);

        wall_x_change = -ball_x + WALL_WIDTH / 2.0;
        wall_y_change = -ball_y + WALL_HEIGHT / 2.0;

        floor_x_change = floor_x + 2.0;
        floor_y_change = -floor_y;

        if (wall_x_change < 0.0)
        {
            ball_x = WALL_WIDTH / 2.0 - ball_x;
            ball_y_velocity = -ball_y_velocity;
        }
        else if (wall_x_change > 0.0)
        {
            ball_x = WALL_WIDTH / 2.0 + ball_x;
            ball_y_velocity = -ball_y_velocity;
        }

        if (floor_y_change < 0.0)
        {
            ball_y = FLOOR_HEIGHT / 2.0 - ball_y;
            ball_y_velocity = -ball_y_velocity;
        }

        ball_x += ball_x_change;
        ball_y += ball_y_change;

        wall_x += wall_x_change;
        wall_y += wall_y_change;

        floor_x += floor_x_change;
        floor_y += floor_y_change;

        count++;
    }

    printf("Simulation complete. Ball position: (%f, %f).\n", ball_x, ball_y);
    printf("Wall position: (%f, %f).\n", wall_x, wall_y);
    printf("Floor position: (%f, %f).\n", floor_x, floor_y);
    return 0;
}