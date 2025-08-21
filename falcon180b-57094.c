//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 20

int main() {
    int i, j;
    char weather[HEIGHT][WIDTH];

    // Initialize weather patterns
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 3;
        }
    }

    // Simulate weather changes over time
    while (1) {
        system("clear");
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (weather[i][j] == 0) {
                    printf(" ");
                } else if (weather[i][j] == 1) {
                    printf("*");
                } else {
                    printf("#");
                }
            }
            printf("\n");
        }
        sleep(1);
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (weather[i][j] == 0) {
                    if (rand() % 2 == 0) {
                        weather[i][j] = 1;
                    }
                } else if (weather[i][j] == 1) {
                    if (rand() % 3 == 0) {
                        weather[i][j] = 2;
                    } else if (rand() % 2 == 0) {
                        weather[i][j] = 0;
                    }
                } else {
                    if (rand() % 4 == 0) {
                        weather[i][j] = 1;
                    } else if (rand() % 2 == 0) {
                        weather[i][j] = 0;
                    }
                }
            }
        }
    }

    return 0;
}