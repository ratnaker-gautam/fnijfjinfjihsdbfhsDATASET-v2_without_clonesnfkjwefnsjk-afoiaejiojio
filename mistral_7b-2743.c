//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define WIDTH 50
#define HEIGHT 50
#define CAR_COUNT 20

typedef struct {
    int x, y;
} Car;

void print_grid(bool grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(grid[j][i] ? "\033[1;31m\u2588" : "\033[0m\u2591");
        }
        printf("\n");
    }
}

void add_car(Car *cars, int len, int x, int y) {
    if (len < CAR_COUNT) {
        cars[len].x = x;
        cars[len].y = y;
        len++;
    }
}

int count_neighbors(bool grid[WIDTH][HEIGHT], int x, int y) {
    int count = 0;

    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < WIDTH && j >= 0 && j < HEIGHT && grid[i][j]) {
                count++;
            }
        }
    }

    return count - (grid[x][y] ? 1 : 0);
}

void step(Car *cars, bool grid[WIDTH][HEIGHT], int len) {
    for (int i = 0; i < len; i++) {
        int n = count_neighbors(grid, cars[i].x, cars[i].y);
        if (n < 2 || n > 3) {
            for (int j = 0; j < len; j++) {
                if (cars[j].x == cars[i].x && cars[j].y == cars[i].y) continue;
                if (!grid[cars[j].x][cars[j].y] && n > 2) {
                    cars[i].x = cars[j].x;
                    cars[i].y = cars[j].y;
                    grid[cars[i].x][cars[i].y] = true;
                    grid[cars[j].x][cars[j].y] = false;
                    break;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Car cars[CAR_COUNT];
    bool grid[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = false;
            if (rand() % 10 < 5) add_car(cars, CAR_COUNT, i, j);
        }
    }

    for (int i = 0; i < 10; i++) {
        step(cars, grid, CAR_COUNT);
        print_grid(grid);
        printf("\n");
        fflush(stdout);
        sleep(0.1);
    }

    return 0;
}