//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define RAIN_CHANCE 30
#define SUN_CHANCE 50
#define CLOUD_CHANCE 70

char weather[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
    weather[0][0] = 'S';
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

int main() {
    init();

    while (1) {
        system("clear");
        draw();
        printf("\nPress any key to simulate weather...\n");
        getchar();

        int chance = rand() % 100;

        if (chance < RAIN_CHANCE) {
            simulateRain();
        } else if (chance < SUN_CHANCE) {
            simulateSun();
        } else {
            simulateClouds();
        }

        getchar();
    }

    return 0;
}

void simulateRain() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    while (y < HEIGHT - 1 && weather[y][x] == '.') {
        weather[y][x] = 'R';
        y++;
    }
}

void simulateSun() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    while (y < HEIGHT - 1 && weather[y][x] == '.') {
        weather[y][x] = 'S';
        y++;
    }
}

void simulateClouds() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    while (y < HEIGHT - 1 && weather[y][x] == '.') {
        weather[y][x] = 'C';
        y++;
    }
}