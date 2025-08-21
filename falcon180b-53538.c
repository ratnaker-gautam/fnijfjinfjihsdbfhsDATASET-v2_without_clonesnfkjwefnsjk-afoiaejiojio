//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8
#define EMPTY '.'
#define BLACK 'B'
#define WHITE 'W'
#define PLAYER1 1
#define PLAYER2 2

char board[SIZE][SIZE];
int current_player = PLAYER1;

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int row, int col) {
    int dir = current_player == PLAYER1? 1 : -1;
    int new_row = row + dir;
    int new_col = col + dir;

    while (new_row >= 0 && new_row < SIZE && new_col >= 0 && new_col < SIZE) {
        if (board[new_row][new_col] == EMPTY) {
            return 0;
        }
        if (board[new_row][new_col] == current_player == PLAYER1? BLACK : WHITE) {
            return 1;
        }
        new_row += dir;
        new_col += dir;
    }

    return 0;
}

int is_game_over() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    init_board();
    while (!is_game_over()) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        while (is_valid_move(row, col)) {
            board[row][col] = current_player == PLAYER1? BLACK : WHITE;
            current_player = current_player == PLAYER1? PLAYER2 : PLAYER1;
            row = rand() % SIZE;
            col = rand() % SIZE;
        }
        print_board();
    }
    return 0;
}