//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define PIECE_EMPTY '-'
#define PIECE_WHITE 'W'
#define PIECE_BLACK 'B'

char board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = PIECE_EMPTY;
        }
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int row, int col) {
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == PIECE_EMPTY) {
        return 1;
    }
    return 0;
}

int count_pieces(char piece) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == piece) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    srand(time(NULL));

    init_board();

    // Place pieces randomly
    for (int i = 0; i < 16; i++) {
        int row = rand() % BOARD_SIZE;
        int col = rand() % BOARD_SIZE;
        while (!is_valid_move(row, col)) {
            row = rand() % BOARD_SIZE;
            col = rand() % BOARD_SIZE;
        }
        board[row][col] = (i % 2 == 0)? PIECE_WHITE : PIECE_BLACK;
    }

    print_board();

    return 0;
}