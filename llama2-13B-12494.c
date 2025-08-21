//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW_SIZE 8
#define COLS 8
#define PIECE_SIZE 3

typedef struct {
    int row;
    int col;
} Piece;

typedef struct {
    Piece player1[ROW_SIZE][COLS];
    Piece player2[ROW_SIZE][COLS];
} Board;

void init_board(Board *board) {
    for (int i = 0; i < ROW_SIZE; i++) {
        for (int j = 0; j < COLS; j++) {
            board->player1[i][j].row = i;
            board->player1[i][j].col = j;
            board->player2[i][j].row = i;
            board->player2[i][j].col = j;
        }
    }
}

void move_piece(Board *board, int player, int row, int col) {
    Piece piece = board->player1[row][col];
    piece.row = player == 1 ? row + 1 : row - 1;
    piece.col = player == 1 ? col + 1 : col - 1;
    board->player1[piece.row][piece.col] = piece;
    board->player2[piece.row][piece.col] = piece;
}

void print_board(Board *board) {
    for (int i = 0; i < ROW_SIZE; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board->player1[i][j].row == i && board->player1[i][j].col == j) {
                printf("P1: ");
            } else if (board->player2[i][j].row == i && board->player2[i][j].col == j) {
                printf("P2: ");
            }
            printf("%d ", board->player1[i][j].row + 1);
            printf("%d ", board->player1[i][j].col + 1);
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));
    Board board;
    init_board(&board);

    for (int i = 0; i < 10; i++) {
        int player = rand() % 2;
        int row = rand() % ROW_SIZE;
        int col = rand() % COLS;
        move_piece(&board, player, row, col);
        print_board(&board);
    }

    return 0;
}