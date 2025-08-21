//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_ROWS 8
#define BOARD_COLS 8
#define PIECE_SIZE 3
#define SQUARE_SIZE 3

typedef struct {
    char color;
    int row;
    int col;
} Piece;

typedef struct {
    Piece pieces[BOARD_ROWS][BOARD_COLS];
    int turn;
} Board;

void init_board(Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            board->pieces[i][j].color = (i % 2) == 0 ? 'X' : 'O';
            board->pieces[i][j].row = i;
            board->pieces[i][j].col = j;
        }
    }
    board->turn = 'X';
}

void print_board(const Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            printf("%c%c%c", board->pieces[i][j].color, (i % 2) == 0 ? " " : "|", (j % 2) == 0 ? " " : "|");
        }
        printf("\n");
    }
}

void move_piece(Board *board, int row, int col) {
    Piece *piece = &board->pieces[row][col];
    if (piece->color == 'X') {
        board->turn = 'O';
    } else {
        board->turn = 'X';
    }
    if (row < 0 || row >= BOARD_ROWS || col < 0 || col >= BOARD_COLS) {
        return;
    }
    board->pieces[row][col].color = board->turn;
    board->pieces[row][col].row = row;
    board->pieces[row][col].col = col;
}

int check_win(const Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            if (board->pieces[i][j].color == 'X' && board->pieces[i][j].row == i && board->pieces[i][j].col == j) {
                return 1;
            }
        }
    }
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            if (board->pieces[i][j].color == 'O' && board->pieces[i][j].row == i && board->pieces[i][j].col == j) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    Board board;
    init_board(&board);
    print_board(&board);
    for (int i = 0; i < 100; i++) {
        int row = rand() % BOARD_ROWS;
        int col = rand() % BOARD_COLS;
        move_piece(&board, row, col);
        print_board(&board);
        if (check_win(&board)) {
            printf("Checkmate! %c won.\n", board.turn);
            return 0;
        }
    }
    printf("Draw.\n");
    return 0;
}