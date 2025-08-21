//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_ROWS 8
#define BOARD_COLS 8
#define PIECE_SIZE 2
#define SQUARE_SIZE 32

typedef struct {
    char color;
    int row;
    int col;
} Piece;

typedef struct {
    Piece player[BOARD_ROWS][BOARD_COLS];
    int player_turn;
    int winner;
} Board;

#define BLACK 0
#define RED 1

void init_board(Board *board) {
    int i, j;
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            board->player[i][j].color = BLACK;
            board->player[i][j].row = i;
            board->player[i][j].col = j;
        }
    }
    board->player_turn = BLACK;
    board->winner = 0;
}

void print_board(Board *board) {
    int i, j;
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            printf("%c%c", board->player[i][j].color == BLACK ? 'X' : 'O', board->player[i][j].color == BLACK ? ' ' : ' ');
        }
        printf("\n");
    }
}

void move_piece(Board *board, int row, int col) {
    int i, j;
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            if (board->player[i][j].color == board->player_turn) {
                if (i == row && j == col) {
                    board->player[i][j].color = board->player_turn;
                    board->player[i][j].row = row;
                    board->player[i][j].col = col;
                    return;
                }
            }
        }
    }
    printf("Invalid move. Please try again.\n");
}

void make_move(Board *board, int row, int col) {
    if (board->player_turn == BLACK) {
        board->player_turn = RED;
    } else {
        board->player_turn = BLACK;
    }
    move_piece(board, row, col);
}

void check_winner(Board *board) {
    int i, j;
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            if (board->player[i][j].color == BLACK && board->player[i][j].row == i && board->player[i][j].col == j) {
                return;
            }
        }
    }
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            if (board->player[i][j].color == RED && board->player[i][j].row == i && board->player[i][j].col == j) {
                return;
            }
        }
    }
    board->winner = 1;
}

int main() {
    srand(time(NULL));
    Board board;
    init_board(&board);

    while (1) {
        print_board(&board);
        int row, col;
        scanf("%d%d", &row, &col);
        make_move(&board, row, col);
        check_winner(&board);
        if (board.winner) {
            break;
        }
    }

    return 0;
}