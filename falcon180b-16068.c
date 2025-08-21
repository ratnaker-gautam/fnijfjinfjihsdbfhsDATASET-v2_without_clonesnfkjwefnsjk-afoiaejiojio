//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 24

void init_board(int board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board(int board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void mark_number(int board[MAX_ROWS][MAX_COLS], int num) {
    int i, j, found = 0;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (board[i][j] == num) {
                board[i][j] = 1;
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
    }
}

int check_win(int board[MAX_ROWS][MAX_COLS]) {
    int i, j, count = 0;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (board[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    int board[MAX_ROWS][MAX_COLS] = {0};
    int i, j, num;
    init_board(board);
    srand(time(NULL));
    for (i = 0; i < MAX_NUMBERS; i++) {
        num = rand() % MAX_NUMBERS + 1;
        mark_number(board, num);
        print_board(board);
        if (check_win(board) == MAX_NUMBERS) {
            printf("Congratulations, you won!\n");
            break;
        }
    }
    return 0;
}