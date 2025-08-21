//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

int board[ROWS][COLS];
int num_matches = 0;
int player = 1;

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = -1;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == -1) {
                printf("_ ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

int check_win() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == -1) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    init_board();
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 10;
        }
    }
    while (!check_win()) {
        printf("Player %d's turn:\n", player);
        print_board();
        int choice;
        scanf("%d", &choice);
        i = choice / COLS;
        j = choice % COLS;
        if (board[i][j]!= -1) {
            board[i][j] = -1;
            num_matches++;
        } else {
            printf("Invalid move.\n");
        }
        if (num_matches == 16) {
            printf("Player %d wins!\n", player);
            break;
        }
        player =!player;
    }
    return 0;
}