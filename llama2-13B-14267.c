//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_ROWS 8
#define BOARD_COLS 8
#define PIECE_TYPES 2
#define MOVES_PER_PLAYER 3

typedef struct {
    char type; // 0: king, 1: checker
    int row;
    int col;
} Piece;

typedef struct {
    Piece pieces[BOARD_ROWS][BOARD_COLS];
    int player; // 0: white, 1: black
} Board;

void init_board(Board *board);
void print_board(const Board *board);
void make_move(Board *board, int row, int col);
void check_winner(const Board *board);

int main() {
    srand(time(NULL));

    Board white_board, black_board;
    init_board(&white_board);
    init_board(&black_board);

    int turn = 0; // 0: white, 1: black

    while (1) {
        if (turn % 2 == 0) {
            // White's turn
            make_move(&white_board, rand() % BOARD_ROWS, rand() % BOARD_COLS);
        } else {
            // Black's turn
            make_move(&black_board, rand() % BOARD_ROWS, rand() % BOARD_COLS);
        }

        check_winner(&white_board);
        check_winner(&black_board);

        if (white_board.player == 1 && black_board.player == 0) {
            break; // White wins
        } else if (white_board.player == 0 && black_board.player == 1) {
            break; // Black wins
        }

        turn++;
    }

    return 0;
}

void init_board(Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            board->pieces[i][j].type = 0; // king
            board->pieces[i][j].row = i;
            board->pieces[i][j].col = j;
        }
    }
}

void print_board(const Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            if (board->pieces[i][j].type == 0) {
                printf("K");
            } else {
                printf("C");
            }
        }
        printf("\n");
    }
}

void make_move(Board *board, int row, int col) {
    Piece piece = board->pieces[row][col];
    if (piece.type == 0) {
        // King
        board->pieces[row][col].type = 1; // Checker
    } else {
        // Checker
        board->pieces[row][col].type = 0; // King
    }
}

void check_winner(const Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            if (board->pieces[i][j].type == 1) {
                // Checker
                if (board->pieces[i][j].row == board->pieces[i][j].col) {
                    // Horizontal win
                    return;
                } else if (board->pieces[i][j].row + board->pieces[i][j].col == BOARD_ROWS * BOARD_COLS) {
                    // Vertical win
                    return;
                }
            }
        }
    }
}