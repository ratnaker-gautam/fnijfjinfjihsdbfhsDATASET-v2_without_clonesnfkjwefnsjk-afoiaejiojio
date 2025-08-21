//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 4
#define COLS 4

int main() {
    int board[ROWS][COLS] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    int num_moves = 0;

    printf("Welcome to the C Memory Game!\n\n");

    printf("Here is the board:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("You have %d moves left.\n", num_moves);

    while (num_moves > 0) {
        printf("Make your move: ");
        int move_row = -1;
        int move_col = -1;

        scanf("%d %d", &move_row, &move_col);

        if (move_row >= 0 && move_row < ROWS && move_col >= 0 && move_col < COLS) {
            if (board[move_row][move_col] == -1) {
                board[move_row][move_col] = num_moves;
                printf("Correct move! You've uncovered the number %d.\n", num_moves);

                printf("Here is the updated board:\n");
                for (int i = 0; i < ROWS; i++) {
                    for (int j = 0; j < COLS; j++) {
                        printf("%d ", board[i][j]);
                    }
                    printf("\n");
                }

                num_moves--;
            } else {
                printf("Incorrect move! You've lost a move.\n");
                num_moves--;
            }
        } else {
            printf("Invalid move! Please enter a valid row and column.\n");
        }

        printf("You have %d moves left.\n", num_moves);
    }

    printf("Game over!\n");

    return 0;
}