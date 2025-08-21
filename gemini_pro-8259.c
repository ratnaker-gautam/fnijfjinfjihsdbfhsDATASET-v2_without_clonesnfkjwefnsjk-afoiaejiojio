//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5
#define M 5

int main(void) {
    int board[N][M];
    int drawn[N*M];
    int i, j, k, n, m, b, d;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            board[i][j] = rand() % (N*M) + 1;
        }
    }

    for (i = 0; i < N*M; i++) {
        drawn[i] = 0;
    }

    while (1) {
        d = rand() % (N*M) + 1;

        if (drawn[d-1] == 0) {
            drawn[d-1] = 1;

            for (i = 0; i < N; i++) {
                for (j = 0; j < M; j++) {
                    if (board[i][j] == d) {
                        board[i][j] = 0;
                    }
                }
            }

            for (i = 0; i < N; i++) {
                b = 1;
                for (j = 0; j < M; j++) {
                    if (board[i][j] != 0) {
                        b = 0;
                    }
                }
                if (b == 1) {
                    printf("Bingo! Row %d\n", i+1);
                    return 0;
                }
            }

            for (j = 0; j < M; j++) {
                b = 1;
                for (i = 0; i < N; i++) {
                    if (board[i][j] != 0) {
                        b = 0;
                    }
                }
                if (b == 1) {
                    printf("Bingo! Column %d\n", j+1);
                    return 0;
                }
            }

            b = 1;
            for (i = 0; i < N; i++) {
                for (j = 0; j < M; j++) {
                    if (i == j && board[i][j] != 0) {
                        b = 0;
                    }
                }
            }
            if (b == 1) {
                printf("Bingo! Diagonal 1\n");
                return 0;
            }

            b = 1;
            for (i = 0; i < N; i++) {
                for (j = 0; j < M; j++) {
                    if (i + j == N - 1 && board[i][j] != 0) {
                        b = 0;
                    }
                }
            }
            if (b == 1) {
                printf("Bingo! Diagonal 2\n");
                return 0;
            }
        }
    }

    return 0;
}