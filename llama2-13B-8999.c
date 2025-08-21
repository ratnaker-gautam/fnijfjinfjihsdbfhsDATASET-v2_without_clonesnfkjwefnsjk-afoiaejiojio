//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8
#define PIECE_SIZE 2

typedef struct {
    char color;
    int row, col;
} Piece;

typedef struct {
    Piece pieces[BOARD_SIZE][BOARD_SIZE];
    int turn;
} Board;

void init_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->pieces[i][j].color = 'X';
            board->pieces[i][j].row = i;
            board->pieces[i][j].col = j;
        }
    }
    board->turn = 1;
}

void move_piece(Board *board, int row, int col) {
    if (board->turn == 1) {
        // Player 1's turn
        if (row < BOARD_SIZE && row >= 0 && col < BOARD_SIZE && col >= 0) {
            board->pieces[row][col].color = 'O';
            board->pieces[row][col].row = row;
            board->pieces[row][col].col = col;
        }
    } else {
        // Player 2's turn
        if (row < BOARD_SIZE && row >= 0 && col < BOARD_SIZE && col >= 0) {
            board->pieces[row][col].color = 'X';
            board->pieces[row][col].row = row;
            board->pieces[row][col].col = col;
        }
    }
    board->turn = board->turn == 1 ? 2 : 1;
}

void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->pieces[i][j].color == 'X') {
                printf("X");
            } else if (board->pieces[i][j].color == 'O') {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Board board;
    init_board(&board);

    for (int i = 0; i < 10; i++) {
        int row, col;
        do {
            row = rand() % BOARD_SIZE;
            col = rand() % BOARD_SIZE;
        } while (board.pieces[row][col].color != ' ');

        move_piece(&board, row, col);
        print_board(&board);
    }

    return 0;
}