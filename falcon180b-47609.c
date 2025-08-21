//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define BOARD_SIZE ROWS * COLS
#define MAX_MOVES 50
#define MAX_SCORE 10000

int board[BOARD_SIZE];
int score = 0;
int moves = 0;
int game_over = 0;

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = 0;
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i * COLS + j]);
        }
        printf("\n");
    }
}

int check_win() {
    for (int i = 0; i < ROWS; i++) {
        if (board[i * COLS] == 1 && board[(i * COLS) + COLS - 1] == 1) {
            return 1;
        }
    }
    for (int j = 0; j < COLS; j++) {
        if (board[j] == 1 && board[(ROWS - 1) * COLS + j] == 1) {
            return 1;
        }
    }
    if (board[0] == 1 && board[BOARD_SIZE - 1] == 1) {
        return 1;
    }
    if (board[ROWS - 1] == 1 && board[0] == 1) {
        return 1;
    }
    return 0;
}

void play_game() {
    int x, y;
    init_board();
    srand(time(NULL));
    for (int i = 0; i < MAX_MOVES; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (board[x * COLS + y] == 0) {
            board[x * COLS + y] = 1;
            moves++;
            score += 10;
            if (check_win()) {
                printf("You win!\n");
                game_over = 1;
                break;
            }
        }
    }
    if (!game_over) {
        printf("Game over. Your score is %d.\n", score);
    }
}

int main() {
    play_game();
    return 0;
}