//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int temp;
    int rain;
} Weather;

void print_weather(Weather weather[SIZE][WIDTH][HEIGHT]) {
    int i, j, k;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < WIDTH; j++) {
            for (k = 0; k < HEIGHT; k++) {
                printf("%d %d ", weather[i][j][k].temp, weather[i][j][k].rain);
            }
            printf("\n");
        }
        printf("\n");
    }
}

void update_weather(Weather weather[SIZE][WIDTH][HEIGHT], int x, int y, int z) {
    if (x < 0 || x >= SIZE || y < 0 || y >= WIDTH || z < 0 || z >= HEIGHT) {
        printf("Invalid coordinates!\n");
        return;
    }

    srand(time(NULL) + x * y * z);

    weather[x][y][z].temp = rand() % 101 - 50;
    weather[x][y][z].rain = rand() % 11;
}

int main() {
    Weather weather[SIZE][WIDTH][HEIGHT];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < HEIGHT; k++) {
                update_weather(weather, i, j, k);
            }
        }
    }

    printf("Initial weather:\n");
    print_weather(weather);

    printf("Simulating weather for next hour...\n");

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < HEIGHT; k++) {
                update_weather(weather, i, j, k);
            }
        }
    }

    printf("\nFinal weather:\n");
    print_weather(weather);

    return 0;
}