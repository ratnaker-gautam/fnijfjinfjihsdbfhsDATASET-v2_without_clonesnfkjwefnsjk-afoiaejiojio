//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE 2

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

void initialize_board(Board *board) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (row < 3 && (row + col) % 2 == 1) {
                board->board[row][col].color = BLACK;
                board->board[row][col].is_king = 0;
            } else if (row > 4 && (row + col) % 2 == 1) {
                board->board[row][col].color = WHITE;
                board->board[row][col].is_king = 0;
            } else {
                board->board[row][col].color = 0;
                board->board[row][col].is_king = 0;
            }
        }
    }
}

void print_board(Board *board) {
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board->board[row][col].color == BLACK) {
                printf("B ");
            } else if (board->board[row][col].color == WHITE) {
                printf("W ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(Board *board, Position *from, Position *to) {
    int color = board->board[from->row][from->col].color;
    int is_king = board->board[from->row][from->col].is_king;

    if (board->board[to->row][to->col].color != 0) {
        return 0;
    }

    if (color == BLACK) {
        if (is_king) {
            if (from->row - to->row == 1 && abs(from->col - to->col) == 1) {
                return 1;
            } else if (from->row - to->row == -1 && abs(from->col - to->col) == 1) {
                return 1;
            }
        } else {
            if (from->row - to->row == 1 && abs(from->col - to->col) == 1) {
                return 1;
            }
        }
    } else if (color == WHITE) {
        if (is_king) {
            if (from->row - to->row == -1 && abs(from->col - to->col) == 1) {
                return 1;
            } else if (from->row - to->row == 1 && abs(from->col - to->col) == 1) {
                return 1;
            }
        } else {
            if (from->row - to->row == -1 && abs(from->col - to->col) == 1) {
                return 1;
            }
        }
    }

    return 0;
}

int make_move(Board *board, Position *from, Position *to) {
    if (!is_valid_move(board, from, to)) {
        return 0;
    }

    int color = board->board[from->row][from->col].color;
    int is_king = board->board[from->row][from->col].is_king;

    board->board[to->row][to->col].color = color;
    board->board[to->row][to->col].is_king = is_king;
    board->board[from->row][from->col].color = 0;
    board->board[from->row][from->col].is_king = 0;

    if (color == BLACK && to->row == 0) {
        board->board[to->row][to->col].is_king = 1;
    } else if (color == WHITE && to->row == 7) {
        board->board[to->row][to->col].is_king = 1;
    }

    return 1;
}

int is_game_over(Board *board) {
    int black_count = 0;
    int white_count = 0;

    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board->board[row][col].color == BLACK) {
                black_count++;
            } else if (board->board[row][col].color == WHITE) {
                white_count++;
            }
        }
    }

    if (black_count == 0 || white_count == 0) {
        return 1;
    }

    return 0;
}

int main() {
    Board board;
    initialize_board(&board);

    int turn = BLACK;

    while (!is_game_over(&board)) {
        print_board(&board);

        printf("Player %d's turn\n", turn);

        Position from;
        Position to;

        printf("Enter the coordinates of the piece you want to move (row, col): ");
        scanf("%d %d", &from.row, &from.col);

        printf("Enter the coordinates of the square you want to move to (row, col): ");
        scanf("%d %d", &to.row, &to.col);

        if (make_move(&board, &from, &to)) {
            turn = (turn == BLACK) ? WHITE : BLACK;
        } else {
            printf("Invalid move.\n");
        }
    }

    print_board(&board);

    if (turn == BLACK) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }

    return 0;
}