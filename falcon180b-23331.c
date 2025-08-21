//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define SHIP_SIZE 3

void draw_ship(int row, int col, char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < SHIP_SIZE; i++) {
        for (j = 0; j < SHIP_SIZE; j++) {
            board[row + i][col + j] = '*';
        }
    }
}

void draw_board(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    int ship_row, ship_col;

    // Initialize the board with asterisks
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '*';
        }
    }

    // Place the ship randomly on the board
    ship_row = rand() % ROWS;
    ship_col = rand() % COLS;
    draw_ship(ship_row, ship_col, board);

    // Print the initial board
    printf("Initial board:\n");
    draw_board(board);

    // Main game loop
    int hit = 0;
    while (!hit) {
        int row, col;
        printf("Enter row and column to fire at (e.g. '1 3'): ");
        scanf("%d %d", &row, &col);

        // Check if the shot hit the ship
        if (row == ship_row && col == ship_col) {
            printf("Hit!\n");
            hit = 1;
        } else {
            printf("Miss.\n");
        }

        // Update the board with the shot
        board[row][col] = 'X';

        // Print the updated board
        printf("Updated board:\n");
        draw_board(board);
    }

    return 0;
}