//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[]) {
    // Create a 5x5 bingo board
    int board[5][5] = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    // Generate random numbers for the bingo board
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            board[i][j] = rand() % 100 + 1;
        }
    }

    // Print the bingo board
    printf("Bingo Board:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Check for a winning combination
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == 0) {
                continue;
            }
            for (int k = 0; k < 5; k++) {
                if (k == j) {
                    continue;
                }
                if (board[i][j] == board[i][k]) {
                    board[i][j] = 0;
                    board[i][k] = 0;
                    if (j == 0 && k == 0) {
                        printf("BINGO!\n");
                        return 0;
                    } else if (j == 0) {
                        printf("BINGO!\n");
                        return 0;
                    } else if (k == 0) {
                        printf("BINGO!\n");
                        return 0;
                    }
                }
            }
        }
    }

    // Print the final bingo board
    printf("Final Bingo Board:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}