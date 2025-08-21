//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define TEMP_MIN -10
#define TEMP_MAX 40

int main() {
    int weather[HEIGHT][WIDTH];
    int temp[HEIGHT][WIDTH];
    int i, j;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 4;
            temp[i][j] = TEMP_MIN + rand() % (TEMP_MAX - TEMP_MIN + 1);
        }
    }

    while (1) {
        system("clear");

        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (weather[i][j] == 0) {
                    printf(". ");
                } else if (weather[i][j] == 1) {
                    printf(" * ");
                } else if (weather[i][j] == 2) {
                    printf(" - ");
                } else if (weather[i][j] == 3) {
                    printf(" + ");
                }
            }
            printf("\n");
        }

        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                printf("%2d", temp[i][j]);
            }
            printf("\n");
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}