//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define DROPS 5000
#define SPEED 2
#define GRAVITY 0.05

int main() {
    int i, j, k = 0;
    int rain[DROPS];
    int temp[HEIGHT][WIDTH];
    int sum = 0;
    int count = 0;
    int max_temp = 0;
    int min_temp = 100;

    srand(time(NULL));

    for (i = 0; i < DROPS; i++) {
        rain[i] = rand() % HEIGHT;
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            temp[i][j] = 20;
        }
    }

    while (k < DROPS) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (i == rain[k]) {
                    temp[i][j] += 2;
                    sum += temp[i][j];
                    if (temp[i][j] > max_temp) {
                        max_temp = temp[i][j];
                    }
                    if (temp[i][j] < min_temp) {
                        min_temp = temp[i][j];
                    }
                }
            }
        }
        k++;
    }

    printf("Maximum temperature: %d\n", max_temp);
    printf("Minimum temperature: %d\n", min_temp);
    printf("Average temperature: %.2f\n", (double)sum / (HEIGHT * WIDTH));

    return 0;
}