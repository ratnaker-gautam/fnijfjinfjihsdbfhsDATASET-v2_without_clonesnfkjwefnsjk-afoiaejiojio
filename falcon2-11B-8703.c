//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int x;
    int y;
    int theta;
} point_t;

typedef struct {
    point_t pos;
    point_t goal;
} robot_t;

int main() {
    robot_t robot = {
        {0, 0, 0},
        {10, 10, 0}
    };

    printf("Starting position: (%d, %d)\n", robot.pos.x, robot.pos.y);
    printf("Goal position: (%d, %d)\n", robot.goal.x, robot.goal.y);

    int direction = 0;
    int distance = 0;

    while (1) {
        if (robot.pos.x == robot.goal.x && robot.pos.y == robot.goal.y) {
            printf("Goal reached!\n");
            break;
        }

        distance = abs(robot.pos.x - robot.goal.x) + abs(robot.pos.y - robot.goal.y);

        switch (direction) {
            case 0:
                if (robot.pos.x < robot.goal.x) {
                    robot.pos.x++;
                    robot.pos.y--;
                } else if (robot.pos.x > robot.goal.x) {
                    robot.pos.x--;
                    robot.pos.y++;
                }
                break;
            case 1:
                if (robot.pos.x < robot.goal.x) {
                    robot.pos.x++;
                    robot.pos.y++;
                } else if (robot.pos.x > robot.goal.x) {
                    robot.pos.x--;
                    robot.pos.y--;
                }
                break;
            case 2:
                if (robot.pos.y < robot.goal.y) {
                    robot.pos.x--;
                    robot.pos.y++;
                } else if (robot.pos.y > robot.goal.y) {
                    robot.pos.x++;
                    robot.pos.y--;
                }
                break;
            case 3:
                if (robot.pos.y < robot.goal.y) {
                    robot.pos.x--;
                    robot.pos.y--;
                } else if (robot.pos.y > robot.goal.y) {
                    robot.pos.x++;
                    robot.pos.y++;
                }
                break;
        }

        if (distance <= 1) {
            direction++;
            if (direction == 4) {
                direction = 0;
            }
        }
    }

    return 0;
}