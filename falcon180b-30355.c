//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define MAX_MINES 20

int board[ROWS][COLS];
int mines_remaining;
int start_time;

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
    mines_remaining = MAX_MINES;
    start_time = time(NULL);
    srand(start_time);
}

void place_mines() {
    int i, j, k;
    for (k = 0; k < MAX_MINES; k++) {
        do {
            i = rand() % ROWS;
            j = rand() % COLS;
        } while (board[i][j] == -1);
        board[i][j] = -1;
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == -1) {
                printf("*");
            } else if (board[i][j] == 1) {
                printf("1");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int reveal_tile(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return 0;
    }
    if (board[row][col] == -1) {
        board[row][col] = 1;
        return 1;
    } else if (board[row][col] == 0) {
        board[row][col] = 1;
        return 0;
    }
    return 0;
}

int check_win() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int row, col, choice;
    char input[2];
    init_board();
    place_mines();
    do {
        print_board();
        printf("\nEnter your move (row, col): ");
        scanf("%d,%d", &row, &col);
        if (reveal_tile(row, col)) {
            if (mines_remaining > 0) {
                mines_remaining--;
            }
        }
        if (check_win()) {
            printf("\nYou won!\n");
            break;
        }
    } while (1);
    return 0;
}