//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY ' '
#define KING 'K'

typedef struct {
    char color;
    char king;
} piece;

typedef struct {
    piece board[BOARD_SIZE][BOARD_SIZE];
} board;

void init_board(board *b) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    b->board[i][j].color = BLACK;
                } else if (i > 4) {
                    b->board[i][j].color = WHITE;
                } else {
                    b->board[i][j].color = EMPTY;
                }
            } else {
                b->board[i][j].color = EMPTY;
            }
        }
    }
}

void print_board(board *b) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (b->board[i][j].color == EMPTY) {
                printf("  ");
            } else {
                printf("%c%c", b->board[i][j].color, b->board[i][j].king ? 'K' : ' ');
            }
        }
        printf("\n");
    }
}

int valid_move(board *b, int from_row, int from_col, int to_row, int to_col) {
    // Check if the move is diagonal.
    if (abs(from_row - to_row) != abs(from_col - to_col)) {
        return 0;
    }

    // Check if the destination square is empty.
    if (b->board[to_row][to_col].color != EMPTY) {
        return 0;
    }

    // Check if the move is a single jump.
    if (abs(from_row - to_row) == 1) {
        return 1;
    }

    // Check if the move is a multiple jump.
    int jump_row = (from_row + to_row) / 2;
    int jump_col = (from_col + to_col) / 2;
    if (b->board[jump_row][jump_col].color != EMPTY &&
        b->board[jump_row][jump_col].color != b->board[from_row][from_col].color) {
        return 1;
    }

    return 0;
}

void make_move(board *b, int from_row, int from_col, int to_row, int to_col) {
    // Move the piece.
    b->board[to_row][to_col] = b->board[from_row][from_col];

    // Check if the piece has become a king.
    if ((b->board[to_row][to_col].color == WHITE && to_row == 0) ||
        (b->board[to_row][to_col].color == BLACK && to_row == BOARD_SIZE - 1)) {
        b->board[to_row][to_col].king = 1;
    }

    // Remove the piece from its original square.
    b->board[from_row][from_col].color = EMPTY;
}

int game_over(board *b) {
    // Check if either player has no pieces left.
    int white_count = 0;
    int black_count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (b->board[i][j].color == WHITE) {
                white_count++;
            } else if (b->board[i][j].color == BLACK) {
                black_count++;
            }
        }
    }
    if (white_count == 0 || black_count == 0) {
        return 1;
    }

    // Check if either player has no legal moves.
    int white_can_move = 0;
    int black_can_move = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (b->board[i][j].color == WHITE) {
                if (valid_move(b, i, j, i + 1, j + 1) || valid_move(b, i, j, i + 1, j - 1)) {
                    white_can_move = 1;
                }
            } else if (b->board[i][j].color == BLACK) {
                if (valid_move(b, i, j, i - 1, j + 1) || valid_move(b, i, j, i - 1, j - 1)) {
                    black_can_move = 1;
                }
            }
        }
    }
    if (!white_can_move && !black_can_move) {
        return 1;
    }

    return 0;
}

int main() {
    board b;
    init_board(&b);

    int turn = WHITE;
    while (!game_over(&b)) {
        print_board(&b);

        int from_row, from_col, to_row, to_col;
        printf("%s's turn:\n", turn == WHITE ? "White" : "Black");
        printf("Enter the coordinates of the piece you want to move (row, column): ");
        scanf("%d %d", &from_row, &from_col);
        printf("Enter the coordinates of the square you want to move to (row, column): ");
        scanf("%d %d", &to_row, &to_col);

        // Check if the move is valid.
        if (!valid_move(&b, from_row - 1, from_col - 1, to_row - 1, to_col - 1)) {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move.
        make_move(&b, from_row - 1, from_col - 1, to_row - 1, to_col - 1);

        // Switch turns.
        turn = turn == WHITE ? BLACK : WHITE;
    }

    print_board(&b);
    if (turn == WHITE) {
        printf("Black wins!\n");
    } else {
        printf("White wins!\n");
    }

    return 0;
}