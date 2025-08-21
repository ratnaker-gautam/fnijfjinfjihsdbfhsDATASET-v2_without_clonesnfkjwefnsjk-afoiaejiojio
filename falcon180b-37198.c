//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50

int main() {
    int board[ROWS][COLS];
    int i, j;

    // Initialize the board with random weather patterns
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 3;
        }
    }

    // Print the initial weather conditions
    printf("Initial weather conditions:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            switch (board[i][j]) {
                case 0:
                    printf(". ");
                    break;
                case 1:
                    printf(" * ");
                    break;
                case 2:
                    printf(" # ");
                    break;
            }
        }
        printf("\n");
    }

    // Simulate weather changes over time
    int changes = 0;
    while (changes < 10) {
        changes = 0;
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                int neighbors = 0;
                if (i > 0 && board[i - 1][j]!= board[i][j]) {
                    neighbors++;
                }
                if (i < ROWS - 1 && board[i + 1][j]!= board[i][j]) {
                    neighbors++;
                }
                if (j > 0 && board[i][j - 1]!= board[i][j]) {
                    neighbors++;
                }
                if (j < COLS - 1 && board[i][j + 1]!= board[i][j]) {
                    neighbors++;
                }

                if (neighbors == 3) {
                    board[i][j] = (board[i][j] + 1) % 3;
                    changes++;
                } else if (neighbors!= 2 && rand() % 2 == 0) {
                    board[i][j] = (board[i][j] + 1) % 3;
                    changes++;
                }
            }
        }

        // Print the updated weather conditions
        printf("\nWeather conditions after %d changes:\n", changes);
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                switch (board[i][j]) {
                    case 0:
                        printf(". ");
                        break;
                    case 1:
                        printf(" * ");
                        break;
                    case 2:
                        printf(" # ");
                        break;
                }
            }
            printf("\n");
        }
    }

    return 0;
}