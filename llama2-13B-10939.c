//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_ROWS 8
#define BOARD_COLS 8
#define PIECE_TYPES 2
#define SQUARE_SIZE 5

typedef struct {
    char color; // 'X' or 'O'
    int row;
    int col;
} Piece;

typedef struct {
    Piece pieces[BOARD_ROWS][BOARD_COLS];
    int turn; // 0 for X, 1 for O
} Board;

void init_board(Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            board->pieces[i][j].color = ' '; // empty square
        }
    }
    board->turn = 0; // X's turn
}

void print_board(const Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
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

void move_piece(Board *board, int row, int col) {
    int piece_row = board->pieces[row][col].row;
    int piece_col = board->pieces[row][col].col;

    if (piece_row == row && piece_col == col) {
        // invalid move, piece is already on the same square
        return;
    }

    board->pieces[row][col].color = ' '; // remove piece from previous square
    board->pieces[piece_row][piece_col].color = board->pieces[row][col].color; // move piece to new square

    // update board display
    print_board(board);
}

void make_move(Board *board, int row, int col) {
    if (board->turn == 0) { // X's turn
        move_piece(board, row, col);
        board->turn = 1; // O's turn
    } else { // O's turn
        move_piece(board, row, col);
        board->turn = 0; // X's turn
    }
}

void game_loop(Board *board) {
    int row, col;

    do {
        // display board and wait for user input
        print_board(board);
        printf("Enter row and column (X/O): ");
        scanf("%d%d", &row, &col);

        // make move
        make_move(board, row, col);
    } while (1);
}

int main() {
    Board board;

    init_board(&board);

    game_loop(&board);

    return 0;
}