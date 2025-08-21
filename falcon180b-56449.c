//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int board[5][5];
    int i, j, count = 0;

    // Initialize board with random numbers
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            board[i][j] = rand() % 75 + 1;
        }
    }

    // Print the initial board
    printf("Initial Board:\n");
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Check for a win condition
    while (count < 25) {
        int num = rand() % 75 + 1;
        int x, y;

        // Find an empty spot on the board
        do {
            x = rand() % 5;
            y = rand() % 5;
        } while (board[x][y]!= 0);

        // Update the board with the new number
        board[x][y] = num;
        count++;

        // Print the updated board
        printf("\nRound %d:\n", count);
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Check for a win
        if (count == 25) {
            printf("\nCongratulations! You won in 25 rounds!\n");
            break;
        }
    }

    return 0;
}