//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, j;
    int rows = 20;
    int cols = 30;
    char weather[rows][cols];

    // Initialize weather with random values
    srand(time(0));
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            weather[i][j] = rand() % 3;
        }
    }

    // Print initial weather
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (weather[i][j] == 0) {
                printf(".");
            } else if (weather[i][j] == 1) {
                printf("*");
            } else {
                printf("^");
            }
        }
        printf("\n");
    }

    // Simulate weather changes
    for (int t = 0; t < 1000; t++) {
        for (i = 0; i < rows; i++) {
            for (j = 0; j < cols; j++) {
                int count = 0;
                if (i > 0 && weather[i-1][j] == 1) {
                    count++;
                }
                if (i < rows - 1 && weather[i+1][j] == 1) {
                    count++;
                }
                if (j > 0 && weather[i][j-1] == 1) {
                    count++;
                }
                if (j < cols - 1 && weather[i][j+1] == 1) {
                    count++;
                }
                if (count == 0 && weather[i][j] == 0) {
                    weather[i][j] = 1;
                } else if (count > 3 && weather[i][j] == 1) {
                    weather[i][j] = 0;
                }
            }
        }
        printf("\n");
        for (i = 0; i < rows; i++) {
            for (j = 0; j < cols; j++) {
                if (weather[i][j] == 0) {
                    printf(". ");
                } else if (weather[i][j] == 1) {
                    printf("*");
                } else {
                    printf("^");
                }
            }
            printf("\n");
        }
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}