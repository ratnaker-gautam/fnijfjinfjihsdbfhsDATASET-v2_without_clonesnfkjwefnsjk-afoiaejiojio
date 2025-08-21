//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define BLACK 1
#define WHITE 2

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int color;
    Position position;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void init_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j].color = EMPTY;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i+j) % 2 == 0) {
                board->board[i][j].color = BLACK;
            }
        }
    }

    for (int i = 5; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i+j) % 2 == 0) {
                board->board[i][j].color = WHITE;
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
                case EMPTY:
                    printf("  ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case WHITE:
                    printf("W ");
                    break;
            }
        }
        printf("\n");
    }
}

int is_valid_move(Board *board, Piece *piece, Position *new_position) {
    if (new_position->row < 0 || new_position->row >= BOARD_SIZE || new_position->col < 0 || new_position->col >= BOARD_SIZE) {
        return 0;
    }

    if (board->board[new_position->row][new_position->col].color != EMPTY) {
        return 0;
    }

    if (abs(piece->position.row - new_position->row) != 1 || abs(piece->position.col - new_position->col) != 1) {
        return 0;
    }

    return 1;
}

void make_move(Board *board, Piece *piece, Position *new_position) {
    board->board[piece->position.row][piece->position.col].color = EMPTY;
    board->board[new_position->row][new_position->col].color = piece->color;
    piece->position.row = new_position->row;
    piece->position.col = new_position->col;
}

int main() {
    Board board;
    init_board(&board);

    Piece piece;
    piece.color = BLACK;
    piece.position.row = 2;
    piece.position.col = 3;

    Position new_position;
    new_position.row = 3;
    new_position.col = 4;

    if (is_valid_move(&board, &piece, &new_position)) {
        make_move(&board, &piece, &new_position);
    }

    print_board(&board);

    return 0;
}