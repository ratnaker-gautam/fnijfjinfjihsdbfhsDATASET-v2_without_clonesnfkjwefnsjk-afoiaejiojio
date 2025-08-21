//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 25
#define MAX_COLS 50

int main() {
    char board[MAX_ROWS][MAX_COLS];
    int player, computer;
    int rows, cols;

    // Initialize the board
    for (rows = 0; rows < MAX_ROWS; rows++) {
        for (cols = 0; cols < MAX_COLS; cols++) {
            board[rows][cols] = '-';
        }
    }

    // Print the board
    for (rows = 0; rows < MAX_ROWS; rows++) {
        for (cols = 0; cols < MAX_COLS; cols++) {
            printf("%c", board[rows][cols]);
        }
        printf("\n");
    }

    // Prompt player for move
    printf("Player's turn.\n");
    scanf("%d %d", &rows, &cols);
    board[rows][cols] = 'X';

    // Print the board after player's move
    for (rows = 0; rows < MAX_ROWS; rows++) {
        for (cols = 0; cols < MAX_COLS; cols++) {
            printf("%c", board[rows][cols]);
        }
        printf("\n");
    }

    // Play the game
    int game_over = 0;
    while (!game_over) {
        // Computer's turn
        computer = rand() % 2;
        if (computer == 0) {
            rows = rand() % MAX_ROWS;
            cols = rand() % MAX_COLS;
            board[rows][cols] = 'O';
        } else {
            rows = rand() % MAX_ROWS;
            cols = rand() % MAX_COLS;
            board[rows][cols] = 'X';
        }

        // Print the board after computer's move
        for (rows = 0; rows < MAX_ROWS; rows++) {
            for (cols = 0; cols < MAX_COLS; cols++) {
                printf("%c", board[rows][cols]);
            }
            printf("\n");
        }

        // Check for winner
        int row, col;
        int win_rows[3] = {0, 1, 2};
        int win_cols[3] = {0, 1, 2};
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 3; col++) {
                if (board[win_rows[row]][win_cols[col]] == 'X' || board[win_rows[row]][win_cols[col]] == 'O') {
                    game_over = 1;
                    if (board[win_rows[row]][win_cols[col]] == 'X') {
                        printf("Player wins!\n");
                    } else {
                        printf("Computer wins!\n");
                    }
                }
            }
        }

        // Prompt player for move
        printf("Player's turn.\n");
        scanf("%d %d", &rows, &cols);
        board[rows][cols] = 'X';

        // Print the board after player's move
        for (rows = 0; rows < MAX_ROWS; rows++) {
            for (cols = 0; cols < MAX_COLS; cols++) {
                printf("%c", board[rows][cols]);
            }
            printf("\n");
        }
    }

    return 0;
}