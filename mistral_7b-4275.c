//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 25
#define MIN_TEMP 0
#define MAX_TEMP 100

int main() {
    int i, j;
    double temperature[SIZE][SIZE];
    double wind_speed[SIZE][SIZE];
    double precipitation[SIZE][SIZE];

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            temperature[i][j] = MIN_TEMP + (double)rand() / (RAND_MAX / (MAX_TEMP - MIN_TEMP) + 1.0);
            wind_speed[i][j] = (double)rand() / RAND_MAX * 10.0;
            precipitation[i][j] = (double)rand() / RAND_MAX * 0.1;
        }
    }

    printf("\nWEATHER SIMULATION\n");
    printf("--------------------\n");

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d,%d: ", i, j);
            printf("Temperature: %.2f°C, Wind Speed: %.2f m/s, Precipitation: %.1f mm\n", temperature[i][j], wind_speed[i][j], precipitation[i][j]);
        }
        printf("\n");
    }

    printf("\nNow, let's see what happens when a storm hits our weather simulation!\n");

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (i > 5 && i < SIZE - 5 && j > 5 && j < SIZE - 5) {
                temperature[i][j] += 10.0; // Storm raises temperature
                wind_speed[i][j] *= 1.5; // Storm increases wind speed
                precipitation[i][j] += 5.0; // Storm increases precipitation
            }
        }
    }

    printf("\nAnd here's the weather after the storm has passed:\n");

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d,%d: ", i, j);
            printf("Temperature: %.2f°C, Wind Speed: %.2f m/s, Precipitation: %.1f mm\n", temperature[i][j], wind_speed[i][j], precipitation[i][j]);
        }
        printf("\n");
    }

    return 0;
}