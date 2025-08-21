//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define TEMP_MIN 0
#define TEMP_MAX 100

typedef struct {
    int x;
    int y;
    int temp;
} Cell;

Cell weather[HEIGHT][WIDTH];

void initWeather() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            weather[i][j].temp = rand() % (TEMP_MAX - TEMP_MIN) + TEMP_MIN;
        }
    }
}

void printWeather() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%d ", weather[i][j].temp);
        }
        printf("\n");
    }
}

void updateWeather() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            int sum = 0;
            for(int k = -1; k <= 1; k++) {
                for(int l = -1; l <= 1; l++) {
                    sum += weather[(i + k + HEIGHT) % HEIGHT][(j + l + WIDTH) % WIDTH].temp;
                }
            }
            weather[i][j].temp = (weather[i][j].temp + sum / 9) % TEMP_MAX;
        }
    }
}

int main() {
    srand(time(NULL));
    initWeather();

    while(1) {
        system("clear");
        printWeather();
        updateWeather();
        usleep(100000);
    }

    return 0;
}