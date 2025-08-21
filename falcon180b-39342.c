//Falcon-180B DATASET v1.0 Category: Table Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_PIECES 100
#define EMPTY -1
#define BLACK 1
#define WHITE 2
#define MOVE_LEFT 3
#define MOVE_RIGHT 4
#define MOVE_UP 5
#define MOVE_DOWN 6

int board[MAX_ROWS][MAX_COLS];
int piece_count = 0;

void init_board() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void place_piece(int row, int col, int color) {
    board[row][col] = color;
    piece_count++;
}

void move_piece(int row, int col, int dir) {
    int new_row = row;
    int new_col = col;

    switch (dir) {
        case MOVE_LEFT:
            new_col--;
            break;
        case MOVE_RIGHT:
            new_col++;
            break;
        case MOVE_UP:
            new_row--;
            break;
        case MOVE_DOWN:
            new_row++;
            break;
        default:
            break;
    }

    if (new_row >= 0 && new_row < MAX_ROWS && new_col >= 0 && new_col < MAX_COLS && board[new_row][new_col] == EMPTY) {
        board[new_row][new_col] = board[row][col];
        board[row][col] = EMPTY;
    }
}

int main() {
    srand(time(NULL));

    init_board();

    for (int i = 0; i < MAX_PIECES; i++) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        int color = rand() % 2? BLACK : WHITE;
        place_piece(row, col, color);
    }

    print_board();

    return 0;
}