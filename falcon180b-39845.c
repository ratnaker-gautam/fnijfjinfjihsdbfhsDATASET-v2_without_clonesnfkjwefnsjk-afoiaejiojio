//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

int main() {
    int i, j;
    int weather[N][M];
    int count = 0;
    int sum = 0;
    int max = 0;
    int min = 100;
    int avg = 0;
    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            weather[i][j] = rand() % 3;
        }
    }

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (weather[i][j] == 0) {
                printf(".");
            } else if (weather[i][j] == 1) {
                printf("*");
                count++;
            } else if (weather[i][j] == 2) {
                printf("#");
            }
        }
        printf("\n");
    }

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (weather[i][j] == 1) {
                sum += 1;
            } else if (weather[i][j] == 2) {
                sum += 2;
            }
        }
    }

    avg = sum / (N * M);

    printf("\nTotal rain drops: %d\n", count);
    printf("Average rain intensity: %.2f\n", avg);

    return 0;
}