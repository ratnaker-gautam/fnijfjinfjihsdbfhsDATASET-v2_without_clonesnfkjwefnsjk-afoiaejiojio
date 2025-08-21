//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_ROWS 20
#define MAX_COLS 50

// game board
char board[MAX_ROWS][MAX_COLS];

// initialize game board
void init_board() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = '.';
        }
    }
}

// print game board
void print_board() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// check if game is over
bool game_over() {
    // check rows
    for (int i = 0; i < MAX_ROWS; i++) {
        if (board[i][0] == 'X' && board[i][1] == 'X' && board[i][2] == 'X') {
            return true;
        }
    }
    // check columns
    for (int j = 0; j < MAX_COLS; j++) {
        if (board[0][j] == 'X' && board[1][j] == 'X' && board[2][j] == 'X') {
            return true;
        }
    }
    // check diagonals
    if (board[0][0] == 'X' && board[1][1] == 'X' && board[2][2] == 'X') {
        return true;
    }
    if (board[0][2] == 'X' && board[1][1] == 'X' && board[2][0] == 'X') {
        return true;
    }
    return false;
}

// check if move is valid
bool is_valid_move(int row, int col) {
    if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS && board[row][col] == '.') {
        return true;
    }
    return false;
}

// make move
void make_move(int row, int col) {
    if (!is_valid_move(row, col)) {
        printf("Invalid move!\n");
        return;
    }
    if (board[row][col] == '.') {
        board[row][col] = 'X';
    }
}

// main game loop
int main() {
    srand(time(NULL));
    int row, col;
    int player = 1;
    init_board();
    while (!game_over()) {
        print_board();
        row = rand() % MAX_ROWS;
        col = rand() % MAX_COLS;
        make_move(row, col);
        if (game_over()) {
            printf("Player %d wins!\n", player);
            break;
        }
        player++;
    }
    return 0;
}