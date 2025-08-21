//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

int main() {
    int board[ROWS][COLS];
    int i, j;

    // Initialize the board with hidden cards
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = -1;
        }
    }

    // Shuffle the cards
    srand(time(NULL));
    for (i = 0; i < ROWS * COLS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        while (board[row][col]!= -1) {
            row = rand() % ROWS;
            col = rand() % COLS;
        }
        board[row][col] = i + 1;
    }

    // Print the initial board
    printf("Initial board:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Main game loop
    int player = 1;
    int matches = 0;
    while (matches < ROWS * COLS) {
        printf("\nPlayer %d's turn.\n", player);
        int choice1, choice2;
        scanf("%d %d", &choice1, &choice2);
        choice1--; choice2--;

        if (board[choice1][choice2] == -1) {
            printf("Both cards are hidden. Try again.\n");
        } else if (board[choice1][choice2]!= board[choice1][choice2 + 1] &&
                   board[choice1][choice2]!= board[choice1 + 1][choice2]) {
            printf("Cards do not match. Try again.\n");
        } else {
            matches++;
            if (matches == ROWS * COLS) {
                printf("\nCongratulations! You win!\n");
                break;
            } else {
                printf("\nCards match! Your turn continues.\n");
            }
        }
        player = (player % 2)? 1 : 2;
    }

    // Print the final board
    printf("\nFinal board:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}