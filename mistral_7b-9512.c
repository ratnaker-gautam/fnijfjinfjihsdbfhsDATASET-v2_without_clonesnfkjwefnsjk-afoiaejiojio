//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int main() {
    srand(time(NULL)); // Initialize random seed

    int weather[ROWS][COLS]; // 2D array to store weather conditions

    // Initialize weather conditions randomly
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            weather[i][j] = rand() % 3;
        }
    }

    printf("Initial weather conditions:\n");
    print_2d_array(weather, ROWS, COLS);

    // Weather simulation using multivariable conditions
    for (int day = 1; day <= 5; day++) {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                int sun = rand() % 10; // Generate random sun intensity (0-9)
                int rain_chance = rand() % 10; // Generate random rain chance (0-9)

                if (weather[i][j] == 0 && sun > 5) { // Sunny day with high sun intensity
                    weather[i][j] = 0;
                } else if (weather[i][j] == 0 && sun <= 5 && rain_chance > 5) { // Sunny day with low sun intensity and high rain chance
                    weather[i][j] = 2;
                } else if (weather[i][j] == 1) { // Cloudy day
                    if (sun > 5) { // Cloudy day with high sun intensity
                        weather[i][j] = 0;
                    } else { // Cloudy day with low sun intensity
                        weather[i][j] = 1;
                    }
                } else if (weather[i][j] == 2) { // Rainy day
                    if (sun > 5) { // Rainy day with high sun intensity
                        weather[i][j] = 1; // Change to cloudy since rain can't occur with high sun intensity
                    } else { // Rainy day with low sun intensity
                        weather[i][j] = 2;
                    }
                }
            }
        }

        printf("\nDay %d weather conditions:\n", day);
        print_2d_array(weather, ROWS, COLS);
    }

    return 0;
}

void print_2d_array(int arr[][COLS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}