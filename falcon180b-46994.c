//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAIN 10
#define MAX_WIND 10
#define MAX_TEMP 40
#define MIN_TEMP -40
#define INIT_RAIN 0
#define INIT_WIND 0
#define INIT_TEMP 20
#define NUM_CELLS (WIDTH * HEIGHT)

typedef struct {
    int rain;
    int wind;
    int temp;
} Cell;

Cell cells[NUM_CELLS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CELLS; i++) {
        cells[i].rain = INIT_RAIN;
        cells[i].wind = INIT_WIND;
        cells[i].temp = INIT_TEMP;
    }
}

void print() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", cells[y * WIDTH + x].temp >= 0? '.' : '*');
        }
        printf("\n");
    }
}

void update() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;
            int rain = rand() % MAX_RAIN + 1;
            int wind = rand() % MAX_WIND + 1;
            int temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

            if (rain > cells[index].rain) {
                cells[index].rain = rain;
            }

            if (wind > cells[index].wind) {
                cells[index].wind = wind;
            }

            if (temp > cells[index].temp) {
                cells[index].temp = temp;
            }
        }
    }
}

int main() {
    init();
    while (1) {
        print();
        update();
        usleep(100000);
    }
    return 0;
}