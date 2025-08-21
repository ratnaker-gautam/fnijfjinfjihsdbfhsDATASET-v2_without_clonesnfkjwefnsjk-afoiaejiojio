//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define NUM_ROBOTS 5

int map[ROWS][COLS] = {
    {0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0},
    {0, 1, 0, 1, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0}
};

int robot_positions[NUM_ROBOTS][2] = {
    {0, 0},
    {0, 1},
    {1, 1},
    {2, 1},
    {3, 1}
};

int robot_directions[NUM_ROBOTS] = {
    1, 0, 1, 0, -1
};

void print_map() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (map[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_robot(int index) {
    int x = robot_positions[index][0];
    int y = robot_positions[index][1];
    int dir = robot_directions[index];

    if (map[y][x] == 1) {
        robot_directions[index] = -dir;
    }

    x += dir;
    y += dir;

    if (x >= 0 && x < COLS && y >= 0 && y < ROWS && map[y][x] == 0) {
        robot_positions[index][0] = x;
        robot_positions[index][1] = y;
    } else {
        robot_directions[index] = -dir;
    }
}

void update_robots() {
    int i;

    for (i = 0; i < NUM_ROBOTS; i++) {
        move_robot(i);
    }
}

int main() {
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_ROBOTS; i++) {
        robot_positions[i][0] = rand() % COLS;
        robot_positions[i][1] = rand() % ROWS;
        robot_directions[i] = rand() % 2? 1 : -1;
    }

    while (1) {
        system("clear");
        print_map();

        for (i = 0; i < NUM_ROBOTS; i++) {
            printf("R%d: (%d, %d) dir: %d\n", i + 1, robot_positions[i][0], robot_positions[i][1], robot_directions[i]);
        }

        update_robots();

        usleep(100000);
    }

    return 0;
}