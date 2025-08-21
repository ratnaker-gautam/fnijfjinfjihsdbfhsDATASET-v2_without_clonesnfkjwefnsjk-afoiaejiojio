//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

typedef struct {
    int x, y;
    double temp;
    double wind;
    double rain;
} Weather;

int main() {
    srand(time(NULL));

    // Create a 2D array of weather data
    Weather weather[10][10];

    // Initialize the weather data with random values
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            weather[i][j].x = i;
            weather[i][j].y = j;
            weather[i][j].temp = (rand() % 100) / 10.0;
            weather[i][j].wind = (rand() % 100) / 10.0;
            weather[i][j].rain = (rand() % 100) / 10.0;
        }
    }

    // Print the weather data to the console
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%.1f ", weather[i][j].temp);
        }
        printf("\n");
    }

    printf("\n");

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%.1f ", weather[i][j].wind);
        }
        printf("\n");
    }

    printf("\n");

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%.1f ", weather[i][j].rain);
        }
        printf("\n");
    }

    return 0;
}