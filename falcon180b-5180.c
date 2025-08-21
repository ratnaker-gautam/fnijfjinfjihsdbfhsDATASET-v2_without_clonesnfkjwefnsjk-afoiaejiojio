//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_VEHICLES 10

int maze[NUM_ROWS][NUM_COLS];
int vehicles[NUM_VEHICLES][2];
int num_vehicles = 0;

void init_maze() {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void init_vehicles() {
    int i;
    for (i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i][0] = rand() % NUM_ROWS;
        vehicles[i][1] = rand() % NUM_COLS;
    }
}

void move_vehicle(int id, int direction) {
    int row = vehicles[id][0];
    int col = vehicles[id][1];

    switch (direction) {
        case 0: // up
            row--;
            break;
        case 1: // down
            row++;
            break;
        case 2: // left
            col--;
            break;
        case 3: // right
            col++;
            break;
    }

    if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS && maze[row][col] == 0) {
        vehicles[id][0] = row;
        vehicles[id][1] = col;
    } else {
        // collision or out of bounds
        return;
    }
}

void simulate(int num_steps) {
    int i;
    for (i = 0; i < num_steps; i++) {
        int id = rand() % num_vehicles;
        int direction = rand() % 4;
        move_vehicle(id, direction);
    }
}

int main() {
    srand(time(NULL));

    init_maze();
    init_vehicles();

    int num_steps = 1000;
    simulate(num_steps);

    int num_collisions = 0;
    for (int i = 0; i < num_vehicles; i++) {
        if (maze[vehicles[i][0]][vehicles[i][1]] == 1) {
            num_collisions++;
        }
    }

    printf("Number of collisions: %d\n", num_collisions);

    return 0;
}