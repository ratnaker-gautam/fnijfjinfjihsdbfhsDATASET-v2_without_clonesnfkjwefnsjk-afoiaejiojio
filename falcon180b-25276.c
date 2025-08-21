//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAIN 100
#define MAX_TEMP 100

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int temp;
    int rain;
} Cell;

Cell cells[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            cells[i][j].x = i;
            cells[i][j].y = j;
            cells[i][j].width = 1;
            cells[i][j].height = 1;
            cells[i][j].temp = rand() % MAX_TEMP;
            cells[i][j].rain = rand() % MAX_RAIN;
        }
    }
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(" %c ", 219 + (int)((cells[i][j].temp - 0) * 10.0 / MAX_TEMP));
        }
        printf("\n");
    }
}

void simulate() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int temp = cells[i][j].temp;
            int rain = cells[i][j].rain;

            if (temp > 0) {
                temp--;
            } else if (temp < 0) {
                temp++;
            }

            if (rain > 0) {
                rain--;
            } else if (rain < 0) {
                rain++;
            }

            cells[i][j].temp = temp;
            cells[i][j].rain = rain;
        }
    }
}

int main() {
    init();

    while (1) {
        system("clear");
        draw();
        simulate();
        usleep(100000);
    }

    return 0;
}