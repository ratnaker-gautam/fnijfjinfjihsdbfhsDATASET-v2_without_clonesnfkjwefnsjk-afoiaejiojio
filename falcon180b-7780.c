//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 50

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

int main() {
    srand(time(NULL));

    char weather[HEIGHT][WIDTH];
    init_weather(weather);

    while (1) {
        system("clear");
        print_weather(weather);

        int chance_of_rain = rand() % 101;
        if (chance_of_rain <= 50) {
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    if (weather[i][j] == '.') {
                        weather[i][j] = '*';
                    }
                }
            }
        }

        chance_of_rain = rand() % 101;
        if (chance_of_rain <= 50) {
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    if (weather[i][j] == '*') {
                        weather[i][j] = '.';
                    }
                }
            }
        }

        usleep(100000);
    }

    return 0;
}