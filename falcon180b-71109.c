//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define RAIN_CHANCE 30
#define SUN_CHANCE 50

void init_weather(char weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
}

void print_weather(char weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));

    char weather[HEIGHT][WIDTH];
    init_weather(weather);

    while (1) {
        system("clear");
        print_weather(weather);

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (weather[i][j] == '.') {
                    if (rand() % 100 < RAIN_CHANCE) {
                        weather[i][j] = '*';
                    } else if (rand() % 100 < SUN_CHANCE) {
                        weather[i][j] = 'o';
                    }
                } else if (weather[i][j] == '*') {
                    if (rand() % 100 < SUN_CHANCE) {
                        weather[i][j] = '.';
                    }
                } else if (weather[i][j] == 'o') {
                    if (rand() % 100 < RAIN_CHANCE) {
                        weather[i][j] = '.';
                    }
                }
            }
        }

        usleep(100000);
    }

    return 0;
}