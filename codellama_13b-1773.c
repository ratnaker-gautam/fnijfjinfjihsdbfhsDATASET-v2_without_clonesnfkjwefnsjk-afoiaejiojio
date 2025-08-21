//Code Llama-13B DATASET v1.0 Category: Checkers Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 8
#define COLS 8

enum Pieces { EMPTY, BLACK, WHITE };

struct GameState {
    int board[ROWS][COLS];
    int turn;
    int score;
};

void printBoard(struct GameState *state) {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            switch (state->board[row][col]) {
                case EMPTY:
                    printf(" ");
                    break;
                case BLACK:
                    printf("X");
                    break;
                case WHITE:
                    printf("O");
                    break;
            }
        }
        printf("\n");
    }
}

void makeMove(struct GameState *state, int row, int col) {
    if (state->board[row][col] == EMPTY) {
        state->board[row][col] = state->turn;
        state->turn = (state->turn == BLACK) ? WHITE : BLACK;
    }
}

void updateScore(struct GameState *state) {
    state->score = 0;
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (state->board[row][col] == EMPTY) {
                state->score++;
            }
        }
    }
}

int main() {
    struct GameState state = {
        .board = {{EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                  {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                  {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                  {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                  {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                  {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                  {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                  {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY}},
        .turn = BLACK,
        .score = 0
    };

    while (state.score > 0) {
        printBoard(&state);
        printf("\n");
        int row, col;
        printf("Enter row: ");
        scanf("%d", &row);
        printf("Enter col: ");
        scanf("%d", &col);
        makeMove(&state, row, col);
        updateScore(&state);
    }

    printf("Game Over!\n");

    return 0;
}