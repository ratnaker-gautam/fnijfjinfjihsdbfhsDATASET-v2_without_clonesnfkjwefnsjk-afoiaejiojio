//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define NUM_ROBOTS 10
#define ROBOT_RADIUS 2
#define ROBOT_SPEED 5

int maze[HEIGHT][WIDTH];
int robot_x[NUM_ROBOTS], robot_y[NUM_ROBOTS];
int robot_dx[NUM_ROBOTS], robot_dy[NUM_ROBOTS];

void init_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void init_robots() {
    int i;
    for (i = 0; i < NUM_ROBOTS; i++) {
        robot_x[i] = rand() % WIDTH;
        robot_y[i] = rand() % HEIGHT;
        robot_dx[i] = rand() % 3 - 1;
        robot_dy[i] = rand() % 3 - 1;
    }
}

void move_robots() {
    int i;
    for (i = 0; i < NUM_ROBOTS; i++) {
        robot_x[i] += robot_dx[i];
        robot_y[i] += robot_dy[i];
        if (maze[robot_y[i]][robot_x[i]] == 0) {
            robot_dx[i] = rand() % 3 - 1;
            robot_dy[i] = rand() % 3 - 1;
        }
    }
}

void draw_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

void draw_robots() {
    int i;
    for (i = 0; i < NUM_ROBOTS; i++) {
        printf("O");
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    init_robots();

    while (1) {
        system("clear");
        draw_maze();
        draw_robots();
        move_robots();
        usleep(100000);
    }

    return 0;
}