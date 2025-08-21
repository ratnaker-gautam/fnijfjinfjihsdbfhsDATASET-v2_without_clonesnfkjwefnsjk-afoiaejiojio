//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

int weather[N][M];
int count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            weather[i][j] = rand() % 3;
        }
    }
}

void print() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (weather[i][j] == 0) {
                printf(".");
            } else if (weather[i][j] == 1) {
                printf("*");
            } else {
                printf("+");
            }
        }
        printf("\n");
    }
}

void step() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            int sum = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    sum += weather[(i + k + N) % N][(j + l + M) % M];
                }
            }
            if (sum == 3) {
                weather[i][j] = 1;
            } else if (sum == 2) {
                weather[i][j] = 1;
            } else if (sum == 1) {
                weather[i][j] = 0;
            } else if (sum == 0) {
                weather[i][j] = 0;
            } else {
                weather[i][j] = rand() % 3;
            }
        }
    }
    count++;
}

int main() {
    init();
    while (1) {
        print();
        step();
        if (count == 100) {
            break;
        }
    }
    return 0;
}