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
    char piece; // 'X' or 'O'
    int row;
    int col;
} Piece;

typedef struct {
    Piece pieces[BOARD_ROWS][BOARD_COLS];
    int turn; // 0 for X, 1 for O
} Board;

void init_board(Board *board);
void print_board(const Board *board);
void move_piece(Board *board, int row, int col);
void check_game_over(const Board *board);
void print_winner(const Board *board);

int main() {
    srand(time(NULL));

    Board board;
    init_board(&board);

    char player = 'X'; // X or O

    while (1) {
        print_board(&board);
        int move = getchar() - 'A'; // A-H

        if (move < 0 || move >= BOARD_ROWS * BOARD_COLS) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        move_piece(&board, move / BOARD_COLS, move % BOARD_COLS);

        check_game_over(&board);

        if (board.turn == 1) {
            player = 'O'; // switch player
        }

        if (board.turn == 2) {
            break; // game over
        }
    }

    print_winner(&board);

    return 0;
}

void init_board(Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            board->pieces[i][j].piece = ' '; // empty square
        }
    }

    board->turn = 0; // X's turn
}

void print_board(const Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            printf("%c%c", board->pieces[i][j].piece, (j < BOARD_COLS - 1) ? " " : "\n");
        }
    }
}

void move_piece(Board *board, int row, int col) {
    Piece piece = board->pieces[row][col];

    if (piece.piece == 'X') {
        board->pieces[row][col].piece = 'O';
    } else {
        board->pieces[row][col].piece = 'X';
    }

    board->turn = (board->turn + 1) % 2; // switch player
}

void check_game_over(const Board *board) {
    int rows_empty = 0;
    int cols_empty = 0;

    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            if (board->pieces[i][j].piece == ' ') {
                rows_empty++;
            }
        }
    }

    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            if (board->pieces[i][j].piece == ' ') {
                cols_empty++;
            }
        }
    }

    if (rows_empty >= BOARD_ROWS || cols_empty >= BOARD_COLS) {
        printf("Game over! \n");
    }
}

void print_winner(const Board *board) {
    if (board->pieces[BOARD_ROWS - 1][BOARD_COLS - 1].piece == 'X') {
        printf("X wins! \n");
    } else {
        printf("O wins! \n");
    }
}