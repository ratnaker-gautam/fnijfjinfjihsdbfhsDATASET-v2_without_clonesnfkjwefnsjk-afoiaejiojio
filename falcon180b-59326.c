//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define NUM_ROBOTS 10
#define ROBOT_SPEED 5
#define OBSTACLE_DENSITY 50

void init_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2; // 0 for obstacle, 1 for free space
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 0) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_robot(int grid[HEIGHT][WIDTH], int x, int y, int dx, int dy, int id) {
    if (grid[y][x] == 0) {
        printf("Robot %d hit an obstacle at (%d, %d)\n", id, x, y);
        exit(1);
    }
    grid[y][x] = 0;
    grid[y + dy][x + dx] = id + 1;
    x += dx;
    y += dy;
}

int main() {
    srand(time(NULL));
    int grid[HEIGHT][WIDTH];
    init_grid(grid);
    print_grid(grid);

    int robots[NUM_ROBOTS][2];
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i][0] = rand() % WIDTH;
        robots[i][1] = rand() % HEIGHT;
    }

    while (1) {
        for (int i = 0; i < NUM_ROBOTS; i++) {
            int x = robots[i][0];
            int y = robots[i][1];
            int dx = rand() % 3 - 1;
            int dy = rand() % 3 - 1;
            move_robot(grid, x, y, dx, dy, i);
            robots[i][0] = x;
            robots[i][1] = y;
        }
        print_grid(grid);
        usleep(100000);
    }

    return 0;
}