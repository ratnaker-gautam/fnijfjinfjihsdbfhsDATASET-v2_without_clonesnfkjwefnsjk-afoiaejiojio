//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

int main() {
    int weather_map[ROWS][COLS]; //initialize the weather map
    int i, j, k;

    //initialize the weather map with random values
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            weather_map[i][j] = rand() % 3; //0 for sunny, 1 for cloudy, 2 for rainy
        }
    }

    //print the initial weather map
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", weather_map[i][j]);
        }
        printf("\n");
    }

    //simulate the weather changes
    for (k = 0; k < 10; k++) {
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                int left = (i > 0 && j > 0)? weather_map[i - 1][j - 1] : 0;
                int up = (i > 0)? weather_map[i - 1][j] : 0;
                int right = (i < ROWS - 1 && j < COLS - 1)? weather_map[i + 1][j + 1] : 0;
                int down = (i < ROWS - 1)? weather_map[i + 1][j] : 0;

                int sum = left + up + right + down;

                if (sum == 0 || sum == 4) {
                    weather_map[i][j] = 0; //sunny
                } else if (sum == 1 || sum == 3) {
                    weather_map[i][j] = 1; //cloudy
                } else {
                    weather_map[i][j] = 2; //rainy
                }
            }
        }

        //print the updated weather map
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%d ", weather_map[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}