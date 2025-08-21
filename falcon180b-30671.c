//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAIN 10
#define MAX_THUNDER 5
#define MAX_LIGHTNING 3
#define MAX_WIND 10
#define MAX_TEMPERATURE 50
#define MIN_TEMPERATURE -50
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int x, y;
    int rain, thunder, lightning, wind, temperature, humidity;
} Cell;

Cell grid[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].rain = rand() % MAX_RAIN;
            grid[i][j].thunder = rand() % MAX_THUNDER;
            grid[i][j].lightning = rand() % MAX_LIGHTNING;
            grid[i][j].wind = rand() % MAX_WIND;
            grid[i][j].temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE) + MIN_TEMPERATURE;
            grid[i][j].humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY) + MIN_HUMIDITY;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j].rain);
        }
        printf("\n");
    }
}

int main() {
    init();
    print_grid();
    return 0;
}