//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define TEMP_MIN -20
#define TEMP_MAX 50

typedef struct {
    int x, y;
    int temperature;
} Cell;

void init(Cell grid[][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].temperature = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
        }
    }
}

void draw(Cell grid[][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j].temperature);
        }
        printf("\n");
    }
}

void update(Cell grid[][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].temperature += rand() % 5 - 2;
            if (grid[i][j].temperature < TEMP_MIN) {
                grid[i][j].temperature = TEMP_MIN;
            } else if (grid[i][j].temperature > TEMP_MAX) {
                grid[i][j].temperature = TEMP_MAX;
            }
        }
    }
}

int main() {
    srand(time(0));

    Cell grid[HEIGHT][WIDTH];
    init(grid);

    while (1) {
        draw(grid);
        update(grid);
        usleep(100000);
    }

    return 0;
}