//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3
#define MAX_DELAY 100000
#define MIN_DELAY 1000
#define DELAY_STEP 10

typedef struct {
    int x, y;
} Vector;

void draw(Vector car, char grid[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (i == car.y && j == car.x) {
                printf("@");
            } else {
                printf("%c", grid[i][j]);
            }
        }
        printf("\n");
    }
}

void move(Vector* car, char grid[HEIGHT][WIDTH]) {
    car->x += SPEED;
    if (car->x >= WIDTH - 1) {
        car->x = 0;
        car->y++;
        if (car->y >= HEIGHT - 1) {
            car->y = 0;
        }
    }
    if (grid[car->y][car->x] == '#') {
        car->x -= SPEED;
    }
}

int main() {
    srand(time(NULL));
    char grid[HEIGHT][WIDTH];
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            grid[i][j] = rand() % 2? '.' : '#';
        }
    }
    Vector car = { 0, 0 };
    while (1) {
        system("clear");
        draw(car, grid);
        move(&car, grid);
        usleep(rand() % MAX_DELAY + MIN_DELAY);
    }
    return 0;
}