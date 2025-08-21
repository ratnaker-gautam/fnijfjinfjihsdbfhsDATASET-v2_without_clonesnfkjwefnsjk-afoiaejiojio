//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define HEIGHT 50
#define WIDTH 80
#define DROPS 100

int main() {
    int i, j;
    int weather[HEIGHT][WIDTH];
    int drops[HEIGHT][WIDTH];
    int count = 0;
    int max_drops = 0;
    int max_x, max_y;
    int x, y;
    int sum = 0;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 3;
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 1) {
                drops[i][j] = rand() % 3;
                count++;
            } else {
                drops[i][j] = 0;
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (drops[i][j] > max_drops) {
                max_drops = drops[i][j];
                max_x = i;
                max_y = j;
            }
        }
    }

    printf("The weather forecast for today:\n");

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (weather[i][j] == 1) {
                if (drops[i][j] == 1) {
                    printf("*");
                } else if (drops[i][j] == 2) {
                    printf("**");
                } else {
                    printf("***");
                }
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    printf("\nTotal number of drops: %d\n", count);
    printf("Max number of drops at (%d, %d): %d\n", max_x, max_y, max_drops);

    return 0;
}