//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define CELL_SIZE 10

typedef struct WeatherCell {
    double temperature;
    double precipitation;
} WeatherCell;

void initializeWeather(WeatherCell grid[][WIDTH]);
void printGrid(WeatherCell grid[][WIDTH]);
void advect(WeatherCell grid[][WIDTH], int dx, int dy);

int main() {
    srand(time(NULL));

    WeatherCell weather[HEIGHT][WIDTH];

    initializeWeather(weather);

    int steps = 10;

    for (int i = 0; i < steps; i++) {
        printf("Step %d:\n", i);
        printGrid(weather);

        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        if (abs(dx) > 0 || abs(dy) > 0)
            advect(weather, dx, dy);
    }

    return 0;
}

void initializeWeather(WeatherCell grid[][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].temperature = (double) rand() / RAND_MAX * 50;
            grid[i][j].precipitation = 0;
        }
    }
}

void printGrid(WeatherCell grid[][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("(%lf, %lf) ", grid[i][j].temperature, grid[i][j].precipitation);
        }
        printf("\n");
    }
}

void advect(WeatherCell grid[][WIDTH], int dx, int dy) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            double dt = 0.1;
            double dx2 = dx / CELL_SIZE;
            double dy2 = dy / CELL_SIZE;

            grid[i][j].temperature += dt * (grid[i + dy][j + dx].temperature - grid[i][j].temperature) / 2;
            grid[i][j].temperature += dt * (grid[i][j + dx].temperature - grid[i][j].temperature) / 2;
            grid[i][j].temperature += dt * (grid[i + dy][j].temperature - grid[i][j].temperature) / 2;

            grid[i][j].precipitation += dt * (grid[i + dy][j + dx].precipitation - grid[i][j].precipitation) / 2;
            grid[i][j].precipitation += dt * (grid[i][j + dx].precipitation - grid[i][j].precipitation) / 2;
            grid[i][j].precipitation += dt * (grid[i + dy][j].precipitation - grid[i][j].precipitation) / 2;
        }
    }
}