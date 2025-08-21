//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_ROBOTS 4
#define NUM_ROBOTS_INIT 2
#define ROBOT_SPEED 3
#define MAX_ROBOTS 10

typedef struct Robot {
    int x, y;
    int dir;
    int speed;
} Robot;

void init_robot(Robot* r, int x, int y, int dir) {
    r->x = x;
    r->y = y;
    r->dir = dir;
    r->speed = ROBOT_SPEED;
}

void move_robot(Robot* r) {
    int nx = r->x + r->dir;
    int ny = r->y;
    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
        r->x = nx;
        r->y = ny;
    }
}

int main() {
    srand(time(NULL));
    Robot robots[MAX_ROBOTS];
    int num_robots = NUM_ROBOTS_INIT;

    for (int i = 0; i < num_robots; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int dir = rand() % 4;
        init_robot(&robots[i], x, y, dir);
    }

    while (1) {
        system("clear");
        for (int i = 0; i < num_robots; i++) {
            move_robot(&robots[i]);
            printf("%c", 219 + robots[i].dir);
        }
        printf("\n");
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}