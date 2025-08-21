//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_BALLS 75

int main() {
    int i, j, k, n, m, count = 0;
    int board[MAX_ROWS][MAX_COLS] = { {0, 0, 0, 0, 0},
                                        {0, 0, 0, 0, 0},
                                        {0, 0, 0, 0, 0},
                                        {0, 0, 0, 0, 0},
                                        {0, 0, 0, 0, 0} };
    int called_balls[MAX_BALLS];
    char input[10];
    srand(time(NULL));

    // Initialize called balls
    for (k = 0; k < MAX_BALLS; k++) {
        called_balls[k] = 0;
    }

    // Fill the board with numbers
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = rand() % 75 + 1;
        }
    }

    // Print the board
    printf("BINGO Board:\n");
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Main game loop
    while (count < MAX_BALLS) {
        m = rand() % MAX_ROWS;
        n = rand() % MAX_COLS;
        if (board[m][n]!= 0 && called_balls[board[m][n] - 1] == 0) {
            called_balls[board[m][n] - 1] = 1;
            printf("\nBall #%d is %d", count + 1, board[m][n]);
            for (i = 0; i < MAX_ROWS; i++) {
                for (j = 0; j < MAX_COLS; j++) {
                    if (board[i][j] == board[m][n]) {
                        board[i][j] = 0;
                    }
                }
            }
            count++;
        } else {
            printf("\nInvalid ball #%d", count + 1);
        }
        getchar();
    }

    // Check if the player has won
    if (count == MAX_BALLS) {
        printf("\nCongratulations! You won!\n");
    } else {
        printf("\nSorry, you lost.\n");
    }

    return 0;
}