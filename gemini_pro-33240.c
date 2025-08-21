//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 5

int main(void) {
    int bingo_card[N][N];
    int drawn_numbers[N*N];
    int i, j, k, l, count;

    // Initialize the bingo card
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            bingo_card[i][j] = i*N + j + 1;
        }
    }

    // Shuffle the drawn numbers
    for (i = 0; i < N*N; i++) {
        drawn_numbers[i] = i + 1;
    }
    for (i = 0; i < N*N; i++) {
        j = rand() % (N*N);
        k = drawn_numbers[i];
        drawn_numbers[i] = drawn_numbers[j];
        drawn_numbers[j] = k;
    }

    // Play the game
    count = 0;
    for (i = 0; i < N*N; i++) {
        // Find the drawn number in the bingo card
        for (j = 0; j < N; j++) {
            for (k = 0; k < N; k++) {
                if (bingo_card[j][k] == drawn_numbers[i]) {
                    bingo_card[j][k] = 0;
                    count++;
                    // Check for bingo
                    if (count >= N) {
                        // Check for horizontal bingo
                        for (l = 0; l < N; l++) {
                            if (bingo_card[j][l] != 0) {
                                break;
                            }
                        }
                        if (l == N) {
                            printf("Bingo! Horizontal line %d\n", j + 1);
                            return 0;
                        }
                        // Check for vertical bingo
                        for (l = 0; l < N; l++) {
                            if (bingo_card[l][k] != 0) {
                                break;
                            }
                        }
                        if (l == N) {
                            printf("Bingo! Vertical line %d\n", k + 1);
                            return 0;
                        }
                        // Check for diagonal bingo
                        if (j == k) {
                            for (l = 0; l < N; l++) {
                                if (bingo_card[l][l] != 0) {
                                    break;
                                }
                            }
                            if (l == N) {
                                printf("Bingo! Diagonal line 1\n");
                                return 0;
                            }
                        }
                        if (j + k == N - 1) {
                            for (l = 0; l < N; l++) {
                                if (bingo_card[l][N - l - 1] != 0) {
                                    break;
                                }
                            }
                            if (l == N) {
                                printf("Bingo! Diagonal line 2\n");
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }

    // No bingo
    printf("No bingo\n");
    return 0;
}