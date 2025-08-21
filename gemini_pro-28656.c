//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100
#define MAX_STEPS 1000

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int direction; // 0 = up, 1 = right, 2 = down, 3 = left
} Robot;

void moveRobot(Robot *robot) {
    switch (robot->direction) {
        case 0:
            robot->position.y--;
            break;
        case 1:
            robot->position.x++;
            break;
        case 2:
            robot->position.y++;
            break;
        case 3:
            robot->position.x--;
            break;
    }
}

int main() {
    srand(time(NULL));

    Robot robot;
    robot.position.x = rand() % MAX_X;
    robot.position.y = rand() % MAX_Y;
    robot.direction = rand() % 4;

    for (int i = 0; i < MAX_STEPS; i++) {
        if (robot.position.x < 0 || robot.position.x >= MAX_X ||
            robot.position.y < 0 || robot.position.y >= MAX_Y) {
            printf("Robot has reached the edge of the grid.\n");
            break;
        }

        moveRobot(&robot);

        printf("Robot is at position (%d, %d)\n", robot.position.x, robot.position.y);

        if (rand() % 100 < 20) {
            robot.direction = rand() % 4;
        }
    }

    return 0;
}