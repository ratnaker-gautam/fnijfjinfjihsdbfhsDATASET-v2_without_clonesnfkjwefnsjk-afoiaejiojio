//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define RED 1
#define BLACK 2
#define EMPTY 0
#define KING 4

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int color;
    int is_king;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void init_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j].color = EMPTY;
            board->board[i][j].is_king = 0;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                board->board[i][j].color = BLACK;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                board->board[i][j].color = RED;
            }
        }
    }
}

void print_board(Board *board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board->board[i][j].color) {
                case RED:
                    printf("R ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case EMPTY:
                    printf("  ");
                    break;
                case KING:
                    printf("K ");
                    break;
            }
        }
        printf("\n");
    }
}

int is_valid_move(Board *board, Position from, Position to) {
    int dx = abs(to.col - from.col);
    int dy = abs(to.row - from.row);

    if (dx != 1 && dy != 1) {
        return 0;
    }

    if (board->board[from.row][from.col].color == EMPTY) {
        return 0;
    }

    if (board->board[to.row][to.col].color != EMPTY) {
        return 0;
    }

    if (board->board[from.row][from.col].color == RED && to.row > from.row) {
        return 0;
    }

    if (board->board[from.row][from.col].color == BLACK && to.row < from.row) {
        return 0;
    }

    return 1;
}

int is_valid_capture(Board *board, Position from, Position to) {
    int dx = abs(to.col - from.col);
    int dy = abs(to.row - from.row);

    if (dx != 2 || dy != 2) {
        return 0;
    }

    if (board->board[from.row][from.col].color == EMPTY) {
        return 0;
    }

    if (board->board[to.row][to.col].color != EMPTY) {
        return 0;
    }

    int mid_row = (from.row + to.row) / 2;
    int mid_col = (from.col + to.col) / 2;

    if (board->board[mid_row][mid_col].color != board->board[from.row][from.col].color) {
        return 1;
    }

    return 0;
}

int make_move(Board *board, Position from, Position to) {
    if (!is_valid_move(board, from, to)) {
        return 0;
    }

    if (is_valid_capture(board, from, to)) {
        int mid_row = (from.row + to.row) / 2;
        int mid_col = (from.col + to.col) / 2;

        board->board[mid_row][mid_col].color = EMPTY;
    }

    board->board[to.row][to.col] = board->board[from.row][from.col];
    board->board[from.row][from.col].color = EMPTY;

    if ((board->board[to.row][to.col].color == RED && to.row == 0) || (board->board[to.row][to.col].color == BLACK && to.row == BOARD_SIZE - 1)) {
        board->board[to.row][to.col].is_king = 1;
    }

    return 1;
}

int main() {
    Board board;
    init_board(&board);
    print_board(&board);

    while (1) {
        Position from, to;
        printf("Enter move (from row, from col, to row, to col): ");
        scanf("%d %d %d %d", &from.row, &from.col, &to.row, &to.col);

        if (!is_valid_move(&board, from, to)) {
            printf("Invalid move!\n");
            continue;
        }

        if (!make_move(&board, from, to)) {
            printf("Invalid move!\n");
            continue;
        }

        print_board(&board);
    }

    return 0;
}