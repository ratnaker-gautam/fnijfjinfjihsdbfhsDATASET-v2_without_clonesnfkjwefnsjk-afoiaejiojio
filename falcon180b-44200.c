//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define SIZE 10
#define NUM_ROBOTS 5
#define ROBOT_SPEED 3

void draw_map(int map[][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (map[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw_robot(int x, int y) {
    printf("R");
}

void move_robot(int map[][HEIGHT], int x, int y, int dx, int dy) {
    if (map[y][x] == 0 && map[y][x + dx] == 0 && map[y + dy][x + dx] == 0) {
        map[y][x] = 1;
        map[y][x + dx] = 1;
        map[y + dy][x + dx] = 1;
        x += dx;
        y += dy;
    }
}

int main() {
    srand(time(NULL));
    int map[HEIGHT][WIDTH];
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 2;
        }
    }
    draw_map(map);

    int robots[NUM_ROBOTS][2];
    for (i = 0; i < NUM_ROBOTS; i++) {
        robots[i][0] = rand() % WIDTH;
        robots[i][1] = rand() % HEIGHT;
        while (map[robots[i][1]][robots[i][0]]!= 0) {
            robots[i][0] = rand() % WIDTH;
            robots[i][1] = rand() % HEIGHT;
        }
        draw_robot(robots[i][0], robots[i][1]);
    }

    int dx, dy;
    for (i = 0; i < NUM_ROBOTS; i++) {
        dx = 0;
        dy = 0;
        if (rand() % 2 == 0) {
            dx = -1;
        } else {
            dx = 1;
        }
        if (rand() % 2 == 0) {
            dy = -1;
        } else {
            dy = 1;
        }
        move_robot(map, robots[i][0], robots[i][1], dx, dy);
    }

    return 0;
}