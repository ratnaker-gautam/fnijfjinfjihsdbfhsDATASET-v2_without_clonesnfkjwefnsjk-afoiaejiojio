//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DIMENSIONS 3
#define MAX_STEPS 1000

typedef struct {
    int position[DIMENSIONS];
    int direction;
} Robot;

Robot robot = { {0, 0, 0}, 0 };
int grid[DIMENSIONS][DIMENSIONS][DIMENSIONS];

void print_grid() {
    for (int z = 0; z < DIMENSIONS; z++) {
        for (int y = 0; y < DIMENSIONS; y++) {
            for (int x = 0; x < DIMENSIONS; x++) {
                printf("%d ", grid[x][y][z]);
            }
            printf("\n");
        }
        printf("\n");
    }
}

void move_robot() {
    int new_position[DIMENSIONS];
    for (int i = 0; i < DIMENSIONS; i++) {
        new_position[i] = robot.position[i];
    }
    switch (robot.direction) {
        case 0:
            new_position[0]++;
            break;
        case 1:
            new_position[1]++;
            break;
        case 2:
            new_position[2]++;
            break;
        case 3:
            new_position[0]--;
            break;
        case 4:
            new_position[1]--;
            break;
        case 5:
            new_position[2]--;
            break;
    }
    if (new_position[0] < 0 || new_position[0] >= DIMENSIONS ||
        new_position[1] < 0 || new_position[1] >= DIMENSIONS ||
        new_position[2] < 0 || new_position[2] >= DIMENSIONS) {
        return;
    }
    robot.position[0] = new_position[0];
    robot.position[1] = new_position[1];
    robot.position[2] = new_position[2];
    grid[robot.position[0]][robot.position[1]][robot.position[2]]++;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < DIMENSIONS; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            for (int k = 0; k < DIMENSIONS; k++) {
                grid[i][j][k] = 0;
            }
        }
    }
    for (int i = 0; i < MAX_STEPS; i++) {
        robot.direction = rand() % 6;
        move_robot();
    }
    print_grid();
    return 0;
}