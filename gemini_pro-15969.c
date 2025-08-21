//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

int main() {
    int bingo[BINGO_SIZE][BINGO_SIZE];
    int called[BINGO_SIZE][BINGO_SIZE];
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    int called_count = 0;
    int winning_count = 0;
    int winning_row = -1;
    int winning_col = -1;
    int winning_diag = -1;

    // Initialize the bingo card
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            bingo[i][j] = (i * BINGO_SIZE) + j + 1;
            called[i][j] = 0;
        }
    }

    // Shuffle the bingo card
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            k = rand() % BINGO_SIZE;
            l = rand() % BINGO_SIZE;
            m = bingo[i][j];
            bingo[i][j] = bingo[k][l];
            bingo[k][l] = m;
        }
    }

    // Print the bingo card
    printf("The bingo card is:\n");
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", bingo[i][j]);
        }
        printf("\n");
    }

    // Call the bingo numbers
    while (called_count < BINGO_SIZE * BINGO_SIZE) {
        // Get a random number
        n = rand() % (BINGO_SIZE * BINGO_SIZE) + 1;

        // Mark the number as called
        for (i = 0; i < BINGO_SIZE; i++) {
            for (j = 0; j < BINGO_SIZE; j++) {
                if (bingo[i][j] == n) {
                    called[i][j] = 1;
                    called_count++;
                }
            }
        }

        // Check for a winner
        for (i = 0; i < BINGO_SIZE; i++) {
            // Check for a winning row
            winning_count = 0;
            for (j = 0; j < BINGO_SIZE; j++) {
                if (called[i][j] == 1) {
                    winning_count++;
                }
            }
            if (winning_count == BINGO_SIZE) {
                winning_row = i;
                break;
            }

            // Check for a winning column
            winning_count = 0;
            for (j = 0; j < BINGO_SIZE; j++) {
                if (called[j][i] == 1) {
                    winning_count++;
                }
            }
            if (winning_count == BINGO_SIZE) {
                winning_col = i;
                break;
            }

            // Check for a winning diagonal
            winning_count = 0;
            for (j = 0; j < BINGO_SIZE; j++) {
                if (called[j][j] == 1) {
                    winning_count++;
                }
            }
            if (winning_count == BINGO_SIZE) {
                winning_diag = 0;
                break;
            }

            winning_count = 0;
            for (j = 0; j < BINGO_SIZE; j++) {
                if (called[j][BINGO_SIZE - j - 1] == 1) {
                    winning_count++;
                }
            }
            if (winning_count == BINGO_SIZE) {
                winning_diag = 1;
                break;
            }
        }

        // Print the called numbers
        printf("The called numbers are:\n");
        for (i = 0; i < BINGO_SIZE; i++) {
            for (j = 0; j < BINGO_SIZE; j++) {
                if (called[i][j] == 1) {
                    printf("%2d ", bingo[i][j]);
                }
            }
        }
        printf("\n");

        // Check if there is a winner
        if (winning_row != -1 || winning_col != -1 || winning_diag != -1) {
            break;
        }
    }

    // Print the winning message
    if (winning_row != -1) {
        printf("Player %d wins with a row!\n", winning_row + 1);
    } else if (winning_col != -1) {
        printf("Player %d wins with a column!\n", winning_col + 1);
    } else if (winning_diag != -1) {
        if (winning_diag == 0) {
            printf("Player %d wins with a diagonal from top left to bottom right!\n", winning_diag + 1);
        } else {
            printf("Player %d wins with a diagonal from top right to bottom left!\n", winning_diag + 1);
        }
    } else {
        printf("No one wins!\n");
    }

    return 0;
}