//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 51
#define HEIGHT 21

typedef struct {
    int temp;
    int precipitation;
} Weather;

Weather weather[WIDTH][HEIGHT];

void init_weather() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            weather[i][j].temp = rand() % 10 + 5;
            weather[i][j].precipitation = 0;
        }
    }
}

void print_weather() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d%c", weather[i][j].temp, j == HEIGHT - 1 ? '\n' : ' ');
        }
    }
}

void simulate_weather() {
    int i, j, k;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Simulate temperature change based on current and neighboring temperatures
            if (i > 0 && j > 0) {
                weather[i][j].temp += (weather[i - 1][j - 1].temp - weather[i][j].temp) / 8;
            }
            if (i > 0) {
                weather[i][j].temp += (weather[i - 1][j].temp - weather[i][j].temp) / 4;
            }
            if (j > 0) {
                weather[i][j].temp += (weather[i][j - 1].temp - weather[i][j].temp) / 4;
            }
            if (i < WIDTH - 1 && j > 0) {
                weather[i][j].temp += (weather[i + 1][j - 1].temp - weather[i][j].temp) / 8;
            }
            if (i < WIDTH - 1) {
                weather[i][j].temp += (weather[i + 1][j].temp - weather[i][j].temp) / 4;
            }
            if (j < HEIGHT - 1) {
                weather[i][j].temp += (weather[i][j + 1].temp - weather[i][j].temp) / 4;
            }

            // Simulate precipitation based on current temperature
            if (weather[i][j].temp < 5) {
                weather[i][j].precipitation++;
            }

            // Randomly simulate thunderstorms
            if (rand() % 100 < 5) {
                int x, y;
                do {
                    x = rand() % WIDTH;
                    y = rand() % HEIGHT;
                } while (weather[x][y].precipitation > 0);
                weather[i][j].precipitation += 10;
                weather[x][y].precipitation += 10;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_weather();

    for (int day = 1; day <= 10; day++) {
        printf("Day %d:\n", day);
        simulate_weather();
        print_weather();
        printf("\n");
    }

    return 0;
}