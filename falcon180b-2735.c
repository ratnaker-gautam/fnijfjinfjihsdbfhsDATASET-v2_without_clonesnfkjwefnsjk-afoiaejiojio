//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50
#define NUM_ROADS 10
#define NUM_CARS 50
#define DELAY 200

int road_map[ROWS][COLS];
int cars[NUM_CARS][2];

void init_road_map() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            road_map[i][j] = 0;
        }
    }
}

void init_cars() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_CARS; i++) {
        cars[i][0] = rand() % ROWS;
        cars[i][1] = rand() % COLS;
    }
}

void draw_road_map() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (road_map[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void draw_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("C");
        printf("(%d,%d)", cars[i][0], cars[i][1]);
    }
}

int move_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        int x = cars[i][0];
        int y = cars[i][1];
        int dx = 0;
        int dy = 0;
        if (x > 0 && road_map[x-1][y] == 0) {
            dx = -1;
        } else if (x < ROWS-1 && road_map[x+1][y] == 0) {
            dx = 1;
        }
        if (y > 0 && road_map[x][y-1] == 0) {
            dy = -1;
        } else if (y < COLS-1 && road_map[x][y+1] == 0) {
            dy = 1;
        }
        if (dx!= 0 || dy!= 0) {
            road_map[x][y] = 0;
            cars[i][0] += dx;
            cars[i][1] += dy;
            road_map[cars[i][0]][cars[i][1]] = 1;
        }
    }
    return 0;
}

int main() {
    int i;
    init_road_map();
    init_cars();
    while (1) {
        system("clear");
        draw_road_map();
        draw_cars();
        move_cars();
        sleep(DELAY);
    }
    return 0;
}