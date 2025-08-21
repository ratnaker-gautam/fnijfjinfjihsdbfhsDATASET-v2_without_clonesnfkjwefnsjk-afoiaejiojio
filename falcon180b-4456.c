//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define NUM_CELLS (HEIGHT * WIDTH)
#define INITIAL_TEMP 70.0
#define SUN_STRENGTH 5.0
#define WIND_STRENGTH 2.0
#define HUMIDITY 50.0
#define RAIN_CHANCE 30.0

typedef struct {
    double temp;
    double humidity;
    double wind;
    int rain;
} Cell;

void initCells(Cell cells[NUM_CELLS]) {
    for (int i = 0; i < NUM_CELLS; i++) {
        cells[i].temp = INITIAL_TEMP;
        cells[i].humidity = HUMIDITY;
        cells[i].wind = 0.0;
        cells[i].rain = 0;
    }
}

void simulateWeather(Cell cells[NUM_CELLS], int numIterations) {
    srand(time(NULL));

    for (int i = 0; i < numIterations; i++) {
        for (int j = 0; j < NUM_CELLS; j++) {
            cells[j].temp += SUN_STRENGTH + WIND_STRENGTH;

            if (cells[j].temp > 100.0) {
                cells[j].temp = 100.0;
            }

            if (rand() % 100 < RAIN_CHANCE) {
                cells[j].rain = 1;
            }
        }

        for (int j = 0; j < NUM_CELLS; j++) {
            if (cells[j].rain == 1) {
                cells[j].temp -= 5.0;
                cells[j].humidity += 10.0;
            }

            if (cells[j].temp < 0.0) {
                cells[j].temp = 0.0;
            }
        }
    }
}

void printCells(Cell cells[NUM_CELLS]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", cells[(i * WIDTH) + j].temp);
        }
        printf("\n");
    }
}

int main() {
    Cell cells[NUM_CELLS];
    initCells(cells);

    int numIterations = 1000;
    simulateWeather(cells, numIterations);

    printCells(cells);

    return 0;
}