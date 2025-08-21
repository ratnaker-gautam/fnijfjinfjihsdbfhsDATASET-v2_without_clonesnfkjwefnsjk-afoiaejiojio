//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 4
#define NUM_COLS 4

int main() {
    int board[NUM_ROWS][NUM_COLS] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
    int playerScore = 0;
    int computerScore = 0;
    int currentPlayer = 1;

    srand(time(NULL));

    while (1) {
        system("clear");
        printf("Player 1 score: %d\n", playerScore);
        printf("Player 2 score: %d\n", computerScore);

        int row, col;
        if (currentPlayer == 1) {
            row = rand() % NUM_ROWS;
            col = rand() % NUM_COLS;

            if (board[row][col] == 0) {
                board[row][col] = 1;
                playerScore++;
            } else {
                printf("Invalid move!\n");
            }
        } else {
            while (1) {
                row = rand() % NUM_ROWS;
                col = rand() % NUM_COLS;

                if (board[row][col] == 0) {
                    board[row][col] = 2;
                    computerScore++;
                    break;
                }
            }
        }

        if (playerScore == NUM_ROWS * NUM_COLS) {
            printf("Player 1 wins!\n");
            break;
        } else if (computerScore == NUM_ROWS * NUM_COLS) {
            printf("Player 2 wins!\n");
            break;
        }

        currentPlayer = (currentPlayer == 1)? 2 : 1;
    }

    return 0;
}