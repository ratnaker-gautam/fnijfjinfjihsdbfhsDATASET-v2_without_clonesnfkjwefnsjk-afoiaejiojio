//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Define game variables
int score[ROWS][COLS] = {{0}};
int turn = 0;
char player = 'X';

// Define game functions
void init_game();
void print_game();
void make_move(int row, int col);
void check_win();

// Define game main loop
int main() {
    init_game();
    while (1) {
        print_game();
        int move = getchar();
        make_move(move / 10, move % 10);
        check_win();
    }
    return 0;
}

// Define game init function
void init_game() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            score[i][j] = rand() % 2;
        }
    }
    turn = 0;
    player = 'X';
}

// Define game print function
void print_game() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (score[i][j] == 1) {
                printf("X ");
            } else {
                printf("O ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Define game make move function
void make_move(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid move\n");
        return;
    }
    score[row][col] = player;
    player = (player == 'X') ? 'O' : 'X';
}

// Define game check win function
void check_win() {
    for (int i = 0; i < ROWS; i++) {
        if (score[i][0] == score[i][COLS - 1] && score[i][0] == score[i][1] && score[i][0] == score[i][COLS - 2]) {
            printf("Player %c wins\n", player);
            return;
        }
        if (score[i][0] == 0) {
            continue;
        }
        for (int j = 1; j < COLS - 1; j++) {
            if (score[i][j] == score[i][0] && score[i][j] == score[i][j + 1] && score[i][j] == score[i][j - 1]) {
                printf("Player %c wins\n", player);
                return;
            }
        }
    }
}