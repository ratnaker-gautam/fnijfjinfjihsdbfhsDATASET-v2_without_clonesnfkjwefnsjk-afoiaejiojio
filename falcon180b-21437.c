//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 8
#define COLS 8

int board[ROWS][COLS];
int num_moves = 0;

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_pieces(int color) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == color) {
                count++;
            }
        }
    }
    return count;
}

int check_win(int color) {
    int win_count = 0;
    for (int i = 0; i < ROWS; i++) {
        if (count_pieces(color) == 8) {
            win_count++;
        }
    }
    for (int j = 0; j < COLS; j++) {
        if (count_pieces(color) == 8) {
            win_count++;
        }
    }
    if (count_pieces(color) == 8) {
        win_count++;
    }
    if (count_pieces(color) == 8) {
        win_count++;
    }
    if (win_count == 1) {
        return 1;
    } else {
        return 0;
    }
}

int check_draw() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int make_move(int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS && board[row][col] == 0) {
        board[row][col] = num_moves % 2 + 1;
        num_moves++;
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(0));
    init_board();
    int player = 1;
    while (1) {
        print_board();
        int move_row, move_col;
        printf("Player %d's turn. Enter your move (row and column): ", player);
        scanf("%d %d", &move_row, &move_col);
        move_row--;
        move_col--;
        if (!make_move(move_row, move_col)) {
            printf("Invalid move. Try again.\n");
            continue;
        }
        if (check_win(player)) {
            printf("Player %d wins!\n", player);
            break;
        } else if (check_draw()) {
            printf("It's a draw.\n");
            break;
        }
        player =!player;
        num_moves++;
    }
    return 0;
}