//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10
#define PIECES 4
#define SIDES 2

// Global variables
int game_state = 0; // 0 = not started, 1 = in progress, 2 = finished
int player_turn = 0; // 0 = X, 1 = O
int pieces[PIECES][TABLE_ROWS][TABLE_COLS];

// Function prototypes
void init_game();
void print_game_state();
void make_move(int row, int col);
void check_win();
void reset_game();

int main() {
    srand(time(NULL));
    init_game();

    while (game_state == 1) {
        print_game_state();
        player_turn = (player_turn + 1) % 2; // alternate turns
        int move = player_turn * 10 + rand() % 10; // random move
        make_move(move / 10, move % 10);
        check_win();
    }

    reset_game();
    return 0;
}

void init_game() {
    for (int i = 0; i < PIECES; i++) {
        for (int j = 0; j < TABLE_ROWS; j++) {
            for (int k = 0; k < TABLE_COLS; k++) {
                pieces[i][j][k] = 0; // empty
            }
        }
    }

    for (int i = 0; i < TABLE_ROWS; i++) {
        for (int j = 0; j < TABLE_COLS; j++) {
            pieces[0][i][j] = 1; // X in top-left corner
            pieces[1][i][j] = 2; // O in top-right corner
        }
    }

    game_state = 1; // game not started
}

void print_game_state() {
    for (int i = 0; i < PIECES; i++) {
        for (int j = 0; j < TABLE_ROWS; j++) {
            for (int k = 0; k < TABLE_COLS; k++) {
                printf("%d", pieces[i][j][k]);
                if (k % 2 == 0) {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }
    printf("\n");
}

void make_move(int row, int col) {
    if (pieces[player_turn][row][col] == 0) {
        pieces[player_turn][row][col] = player_turn; // set piece to player's mark
    } else {
        printf("Illegal move. Piece already occupied.\n");
        return;
    }

    if (row == TABLE_ROWS - 1 && col == TABLE_COLS - 1) {
        check_win();
    }
}

void check_win() {
    for (int i = 0; i < PIECES; i++) {
        for (int j = 0; j < TABLE_ROWS; j++) {
            for (int k = 0; k < TABLE_COLS; k++) {
                if (pieces[i][j][k] == pieces[i][j][k + 1] &&
                    pieces[i][j][k] == pieces[i][j + 1][k] &&
                    pieces[i][j][k] == pieces[i][j + 1][k + 1]) {
                    printf("Player %d wins!", i);
                    game_state = 2; // game finished
                    return;
                }
            }
        }
    }
}

void reset_game() {
    for (int i = 0; i < PIECES; i++) {
        for (int j = 0; j < TABLE_ROWS; j++) {
            for (int k = 0; k < TABLE_COLS; k++) {
                pieces[i][j][k] = 0; // empty
            }
        }
    }

    game_state = 0; // game not started
}