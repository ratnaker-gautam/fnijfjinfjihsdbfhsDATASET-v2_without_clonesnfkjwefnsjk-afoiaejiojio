//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 50
#define DROPS 500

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
            weather[i][j] = rand() % 2;
        }
    }
}

void print_weather(int weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

void simulate_weather(int weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = 0;

            if (i > 0 && weather[i - 1][j] == 1) {
                count++;
            }

            if (i < HEIGHT - 1 && weather[i + 1][j] == 1) {
                count++;
            }

            if (j > 0 && weather[i][j - 1] == 1) {
                count++;
            }

            if (j < WIDTH - 1 && weather[i][j + 1] == 1) {
                count++;
            }

            if (count == 0 && weather[i][j] == 1) {
                weather[i][j] = 0;
            } else if (count > 0 && weather[i][j] == 0) {
                weather[i][j] = 1;
            }
        }
    }

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (weather[y][x] == 0) {
            weather[y][x] = 1;
        }
    }
}