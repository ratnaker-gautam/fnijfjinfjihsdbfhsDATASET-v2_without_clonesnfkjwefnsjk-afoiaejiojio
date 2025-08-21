//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_RAIN 8
#define MAX_TEMP 40

enum {
    CLEAR = 0,
    CLOUDY = 1,
    RAINY = 2
} weather;

typedef struct {
    int x;
    int y;
    int temp;
    int rain;
} cell;

cell grid[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].temp = rand() % MAX_TEMP + 1;
            grid[i][j].rain = rand() % MAX_RAIN + 1;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j].temp);
        }
        printf("\n");
    }
}

void update_weather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].rain > 0) {
                grid[i][j].rain--;
            } else if (grid[i][j].temp > 30 && rand() % 2 == 1) {
                grid[i][j].rain++;
            }
        }
    }
}

void simulate_day() {
    update_weather();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].rain > 0) {
                grid[i][j].temp--;
            } else if (grid[i][j].temp < MAX_TEMP) {
                grid[i][j].temp++;
            }
        }
    }
}

int main() {
    init();
    for (int i = 0; i < 10; i++) {
        printf("Day %d:\n", i + 1);
        print_grid();
        simulate_day();
    }
    return 0;
}