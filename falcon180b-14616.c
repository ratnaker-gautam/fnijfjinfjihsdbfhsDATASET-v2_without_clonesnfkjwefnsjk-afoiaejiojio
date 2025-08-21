//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_TURNS 100

char board[ROWS][COLS];
int player_row, player_col;
int turns_left;

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '*';
        }
    }
}

void draw_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void move(int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS && board[row][col]!= 'X') {
        player_row = row;
        player_col = col;
        board[player_row][player_col] = 'X';
    } else {
        printf("Invalid move.\n");
    }
}

int main() {
    srand(time(NULL));
    init_board();
    draw_board();
    turns_left = MAX_TURNS;

    while (turns_left > 0) {
        int rand_row, rand_col;
        rand_row = rand() % ROWS;
        rand_col = rand() % COLS;
        board[rand_row][rand_col] = 'O';
        draw_board();
        printf("Turns left: %d\n", turns_left);
        if (turns_left == 1) {
            printf("Last turn!\n");
        }
        move(rand_row, rand_col);
        if (player_row == rand_row && player_col == rand_col) {
            printf("You won!\n");
            break;
        } else if (turns_left == 0) {
            printf("You lose.\n");
            break;
        }
        turns_left--;
    }

    return 0;
}