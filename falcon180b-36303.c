//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_RAIN 100

int main() {
    int weather[HEIGHT][WIDTH];
    int i, j;

    // Initialize weather grid with random values
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % MAX_RAIN;
        }
    }

    // Print initial weather grid
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", weather[i][j]);
        }
        printf("\n");
    }

    // Simulate weather changes over time
    int rain = rand() % MAX_RAIN;
    for (int t = 0; t < 100; t++) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                // Add rain to current cell
                weather[i][j] += rain;

                // Check for overflowing cells and redistribute rain
                if (weather[i][j] > MAX_RAIN) {
                    int excess = weather[i][j] - MAX_RAIN;
                    weather[i][j] = MAX_RAIN;

                    // Distribute excess rain to neighboring cells
                    if (i > 0 && weather[i - 1][j] < MAX_RAIN) {
                        weather[i - 1][j] += excess / 2;
                    }
                    if (i < HEIGHT - 1 && weather[i + 1][j] < MAX_RAIN) {
                        weather[i + 1][j] += excess / 2;
                    }
                    if (j > 0 && weather[i][j - 1] < MAX_RAIN) {
                        weather[i][j - 1] += excess / 2;
                    }
                    if (j < WIDTH - 1 && weather[i][j + 1] < MAX_RAIN) {
                        weather[i][j + 1] += excess / 2;
                    }
                }
            }
        }

        // Change rain intensity for next iteration
        rain = rand() % MAX_RAIN;
    }

    // Print final weather grid
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", weather[i][j]);
        }
        printf("\n");
    }

    return 0;
}