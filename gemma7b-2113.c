//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 3

typedef struct Cell {
    char symbol;
    int row, col;
} Cell;

Cell cells[BOARD_SIZE][BOARD_SIZE] = {{ {' ', 0, 0}, {' ', 0, 0}, {' ', 0, 0},
    {' ', 0, 0}, {' ', 0, 0}, {' ', 0, 0},
    {' ', 0, 0}, {' ', 0, 0}, {' ', 0, 0} }};

char player_symbol = 'X';

void draw_board() {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            printf("%c ", cells[r][c].symbol);
        }
        printf("\n");
    }
}

void place_piece(int row, int col) {
    if (cells[row][col].symbol == ' ' && cells[row][col].row == row && cells[row][col].col == col) {
        cells[row][col].symbol = player_symbol;
    }
}

int check_win() {
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++) {
        if (cells[r][0].symbol == cells[r][1].symbol && cells[r][0].symbol == cells[r][2].symbol && cells[r][0].symbol == player_symbol) {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++) {
        if (cells[0][c].symbol == cells[1][c].symbol && cells[0][c].symbol == cells[2][c].symbol && cells[0][c].symbol == player_symbol) {
            return 1;
        }
    }

    // Check diagonals
    if (cells[0][0].symbol == cells[1][1].symbol && cells[0][0].symbol == cells[2][2].symbol && cells[0][0].symbol == player_symbol) {
        return 1;
    }

    // If all cells are occupied and there is no winner, it's a draw
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (cells[r][c].symbol == ' ') {
                return 0;
            }
        }
    }

    return -1;
}

int main() {
    int game_status = 0;

    // Game loop
    while (game_status != 1 && game_status != 0) {
        draw_board();

        // Get player's move
        int row, col;
        printf("Enter row: ");
        scanf("%d", &row);

        printf("Enter column: ");
        scanf("%d", &col);

        place_piece(row, col);

        game_status = check_win();
    }

    draw_board();

    if (game_status == 1) {
        printf("You won!");
    } else if (game_status == 0) {
        printf("It's a draw!");
    } else {
        printf("Error!");
    }

    return 0;
}