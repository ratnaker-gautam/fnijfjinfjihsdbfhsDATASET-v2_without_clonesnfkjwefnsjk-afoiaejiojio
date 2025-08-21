//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

// Function prototypes
void init_weather(int weather[HEIGHT][WIDTH]);
void print_weather(int weather[HEIGHT][WIDTH]);
void simulate_weather(int weather[HEIGHT][WIDTH]);

int main() {
    srand(time(NULL));
    int weather[HEIGHT][WIDTH];
    init_weather(weather);
    while (1) {
        system("clear");
        print_weather(weather);
        simulate_weather(weather);
        usleep(100000);
    }
    return 0;
}

void init_weather(int weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 3;
        }
    }
}

void print_weather(int weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 0) {
                printf("\033[1;31mX\033[0m"); // Red X for rain
            } else if (weather[i][j] == 1) {
                printf("\033[1;34m.\033[0m"); // Blue dot for clouds
            } else {
                printf("\033[1;32m*\033[0m"); // Green star for sun
            }
        }
        printf("\n");
    }
}

void simulate_weather(int weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 0) {
                // Rain
                if (rand() % 2 == 0) {
                    weather[i][j] = 1; // Clouds
                }
            } else if (weather[i][j] == 1) {
                // Clouds
                if (rand() % 3 == 0) {
                    weather[i][j] = 0; // Rain
                } else if (rand() % 2 == 0) {
                    weather[i][j] = 2; // Sun
                }
            } else {
                // Sun
                if (rand() % 4 == 0) {
                    weather[i][j] = 1; // Clouds
                }
            }
        }
    }
}