//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 60
#define DROPS 500

int weather[HEIGHT][WIDTH];
int next_weather[HEIGHT][WIDTH];

void init_weather() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 3;
        }
    }
}

void print_weather(int weather[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            switch (weather[i][j]) {
                case 0:
                    printf(". ");
                    break;
                case 1:
                    printf(" * ");
                    break;
                case 2:
                    printf(" @ ");
                    break;
            }
        }
        printf("\n");
    }
}

void next_day() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int count = 0;
            if (i > 0 && weather[i - 1][j] == 2)
                count++;
            if (i < HEIGHT - 1 && weather[i + 1][j] == 2)
                count++;
            if (j > 0 && weather[i][j - 1] == 2)
                count++;
            if (j < WIDTH - 1 && weather[i][j + 1] == 2)
                count++;

            if (count == 0 && weather[i][j] == 0)
                next_weather[i][j] = 1;
            else if (count == 1 && weather[i][j] == 0)
                next_weather[i][j] = 2;
            else if (count > 1 && weather[i][j] == 0)
                next_weather[i][j] = 0;
            else if (count == 1 && weather[i][j] == 1)
                next_weather[i][j] = 1;
            else if (count > 1 && weather[i][j] == 1)
                next_weather[i][j] = 2;
            else if (count == 1 && weather[i][j] == 2)
                next_weather[i][j] = 1;
            else if (count > 1 && weather[i][j] == 2)
                next_weather[i][j] = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    init_weather();

    int day = 0;
    while (day < DROPS) {
        print_weather(weather);
        next_day();
        day++;
    }

    return 0;
}