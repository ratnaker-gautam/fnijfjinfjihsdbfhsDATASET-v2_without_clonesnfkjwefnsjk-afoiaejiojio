//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define MAX_RAIN 15
#define MAX_SNOW 20

int main() {
    char weather[HEIGHT][WIDTH];
    int i, j;

    // Initialize weather
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }

    // Simulate weather
    srand(time(NULL));
    int rain = rand() % MAX_RAIN + 1;
    int snow = rand() % MAX_SNOW + 1;
    int sunny = HEIGHT - rain - snow;

    for (i = 0; i < rain; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        weather[y][x] = '*';
    }

    for (i = 0; i < snow; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        weather[y][x] = '*';
    }

    for (i = 0; i < sunny; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        weather[y][x] = '*';
    }

    // Print weather
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }

    return 0;
}