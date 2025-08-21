//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Structure to represent the game board
typedef struct {
    char board[ROWS][COLS];
    int score;
} game_board;

// Function to print the game board
void print_board(game_board *board) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to get a random cell index
int get_random_index(game_board *board) {
    int i, j;
    int index = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board->board[i][j] == ' ') {
                index = i * COLS + j;
                break;
            }
        }
        if (index != 0) {
            break;
        }
    }
    return index;
}

// Function to place a marker on a random cell
void place_marker(game_board *board) {
    int index = get_random_index(board);
    board->board[index / COLS][index % COLS] = 'X';
}

// Function to check if a row is won
int check_row(game_board *board, int row) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        if (board->board[i][row] == 'X') {
            for (j = 0; j < COLS; j++) {
                if (board->board[i][j] != 'X') {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}

// Function to check if a column is won
int check_column(game_board *board, int column) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        if (board->board[i][column] == 'X') {
            for (j = 0; j < COLS; j++) {
                if (board->board[j][column] != 'X') {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}

// Function to check if the game is won
int check_game(game_board *board) {
    int row, column;
    for (row = 0; row < ROWS; row++) {
        if (check_row(board, row)) {
            return 1;
        }
    }
    for (column = 0; column < COLS; column++) {
        if (check_column(board, column)) {
            return 1;
        }
    }
    return 0;
}

// Main game loop
void play_game(game_board *board) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board->board[i][j] = ' ';
        }
    }
    place_marker(board);
    print_board(board);
    while (check_game(board) == 0) {
        place_marker(board);
        print_board(board);
    }
    printf("Game Over! score: %d\n", board->score);
}

int main() {
    game_board board;
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board.board[i][j] = ' ';
        }
    }
    play_game(&board);
    return 0;
}