//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

#define VELOCITY 0.1

int main() {
    srand(time(NULL));
    int robot_x = rand() % 100 + 1;
    int robot_y = rand() % 100 + 1;
    int robot_angle = rand() % 360;

    int goal_x = rand() % 100 + 1;
    int goal_y = rand() % 100 + 1;

    while (1) {
        printf("Current position: (%d, %d) facing %d degrees\n", robot_x, robot_y, robot_angle);
        printf("Goal position: (%d, %d)\n", goal_x, goal_y);

        int dx = goal_x - robot_x;
        int dy = goal_y - robot_y;

        double angle = atan2(dy, dx);
        double distance = sqrt(pow(dx, 2) + pow(dy, 2));

        if (distance < 1) {
            printf("Goal reached!\n");
            break;
        }

        int left_speed = VELOCITY * cos(angle - robot_angle);
        int right_speed = VELOCITY * cos(angle - robot_angle - PI / 2);

        if (left_speed > 0 && right_speed > 0) {
            robot_angle += 0.5;
        } else if (left_speed < 0 && right_speed < 0) {
            robot_angle -= 0.5;
        }

        robot_x += left_speed;
        robot_y += right_speed;

        if (robot_x < 1) {
            robot_x = 1;
        } else if (robot_x > 100) {
            robot_x = 100;
        }

        if (robot_y < 1) {
            robot_y = 1;
        } else if (robot_y > 100) {
            robot_y = 100;
        }

        robot_angle = fmod(robot_angle, 360);
    }

    return 0;
}