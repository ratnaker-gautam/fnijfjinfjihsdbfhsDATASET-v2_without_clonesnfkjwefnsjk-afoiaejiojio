//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MAX_CARS 100

int map[SIZE][SIZE];
int cars[MAX_CARS][2];
int num_cars = 0;

void init_map() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            map[i][j] = 0;
        }
    }
}

void add_car(int x, int y) {
    if (num_cars >= MAX_CARS) {
        printf("Too many cars! ");
        exit(1);
    }
    cars[num_cars][0] = x;
    cars[num_cars][1] = y;
    num_cars++;
}

void move_car(int id, int dx, int dy) {
    int x = cars[id][0] + dx;
    int y = cars[id][1] + dy;
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && map[x][y] == 0) {
        cars[id][0] = x;
        cars[id][1] = y;
        map[x][y] = 1;
    } else {
        printf("Car %d crashed! ", id);
        exit(1);
    }
}

int main() {
    srand(time(NULL));
    init_map();
    for (int i = 0; i < 10; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        add_car(x, y);
    }
    while (1) {
        for (int i = 0; i < num_cars; i++) {
            int x = cars[i][0];
            int y = cars[i][1];
            int dir = rand() % 4;
            switch (dir) {
                case 0:
                    move_car(i, 0, 1);
                    break;
                case 1:
                    move_car(i, 0, -1);
                    break;
                case 2:
                    move_car(i, 1, 0);
                    break;
                case 3:
                    move_car(i, -1, 0);
                    break;
            }
        }
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (map[i][j] == 1) {
                    printf("X");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }
        fflush(stdout);
    }
    return 0;
}