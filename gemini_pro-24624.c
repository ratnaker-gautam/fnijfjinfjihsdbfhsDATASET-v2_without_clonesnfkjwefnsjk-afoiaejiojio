//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 8

typedef struct {
    int x, y;
} pos;

typedef struct {
    char piece;
    int color; // 0 for black, 1 for white
    int king;  // 0 for normal, 1 for king
} board_piece;

int check_valid_move(board_piece board[SIZE][SIZE], int sx, int sy, int ex, int ey) {
    if (ex < 0 || ex >= SIZE || ey < 0 || ey >= SIZE) return 0; // Move out of bounds
    if (sx == ex && sy == ey) return 0; // Move to the same position
    if (board[ex][ey].piece != '.') return 0; // Move to a position with a piece
    if (board[sx][sy].piece == '.' || board[sx][sy].color != board[ex][ey].color) return 0; // Move a piece that is not yours

    if (abs(sx - ex) != abs(sy - ey)) return 0; // Move not diagonal
    if (abs(sx - ex) == 1) return 1; // Regular move

    int dx = (ex - sx) / abs(ex - sx);
    int dy = (ey - sy) / abs(ey - sy);
    int mx = sx + dx;
    int my = sy + dy;
    while (mx != ex || my != ey) {
        if (board[mx][my].piece == '.') return 0; // Jump over an empty position
        if (board[mx][my].color == board[sx][sy].color) return 0; // Jump over your own piece
        mx += dx;
        my += dy;
    }

    return 1;
}

void make_move(board_piece board[SIZE][SIZE], int sx, int sy, int ex, int ey) {
    board[ex][ey] = board[sx][sy];
    board[sx][sy].piece = '.';
    if (ex == 0 && board[ex][ey].color == 1) board[ex][ey].king = 1;
    if (ex == SIZE - 1 && board[ex][ey].color == 0) board[ex][ey].king = 1;
}

void print_board(board_piece board[SIZE][SIZE]) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d", i);
        for (int j = 0; j < SIZE; j++) {
            printf(" %c", board[i][j].piece);
        }
        printf("\n");
    }
}

int main() {
    board_piece board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].piece = '.';
            board[i][j].color = -1;
            board[i][j].king = 0;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j].piece = 'b';
                board[i][j].color = 0;
            }
        }
    }

    for (int i = SIZE - 3; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j].piece = 'w';
                board[i][j].color = 1;
            }
        }
    }

    int turn = 0;
    while (1) {
        print_board(board);
        printf("Turn: %s\n", turn == 0 ? "Black" : "White");

        int sx, sy, ex, ey;
        while (1) {
            printf("Enter the position of the piece you want to move (sx, sy): ");
            scanf(" %d %d", &sx, &sy);
            printf("Enter the position you want to move to (ex, ey): ");
            scanf(" %d %d", &ex, &ey);

            if (check_valid_move(board, sx, sy, ex, ey)) {
                break;
            } else {
                printf("Invalid move. Please try again.\n");
            }
        }

        make_move(board, sx, sy, ex, ey);
        turn = 1 - turn;
    }

    return 0;
}