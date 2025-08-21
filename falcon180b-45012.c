//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROBOTS 10
#define MAX_X 20
#define MAX_Y 20
#define MAX_STEPS 1000

typedef struct {
    int x, y;
    int steps;
} Robot;

void init_robot(Robot *robot) {
    robot->x = rand() % MAX_X;
    robot->y = rand() % MAX_Y;
    robot->steps = rand() % MAX_STEPS;
}

void print_robot(Robot robot) {
    printf("Robot (%d,%d) has %d steps left.\n", robot.x, robot.y, robot.steps);
}

int main() {
    srand(time(NULL));

    Robot robots[MAX_ROBOTS];

    for (int i = 0; i < MAX_ROBOTS; i++) {
        init_robot(&robots[i]);
    }

    int num_robots = rand() % MAX_ROBOTS;

    for (int i = 0; i < num_robots; i++) {
        int x = robots[i].x;
        int y = robots[i].y;
        int steps = robots[i].steps;

        while (steps > 0) {
            printf("Robot %d is moving...\n", i + 1);
            if (x > 0 && y > 0 && x < MAX_X - 1 && y < MAX_Y - 1) {
                if (rand() % 2 == 0) {
                    x++;
                } else {
                    y++;
                }
            } else {
                break;
            }
            steps--;
        }

        print_robot(robots[i]);
    }

    return 0;
}