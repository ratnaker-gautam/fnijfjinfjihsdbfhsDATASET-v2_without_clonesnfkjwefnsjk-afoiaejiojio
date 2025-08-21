//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_BOARD_SIZE 6
#define MAX_PLAYERS 2

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char board[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
    char player1[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
    char player2[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
    bool player1_won;
    bool player2_won;
} GameState;

void initialize_game(GameState* state);
void move_piece(GameState* state, Point from, Point to);
bool check_win(GameState* state);
void handle_turn(GameState* state, int player_index);

int main() {
    GameState game = { { { 'X', 'X', 'X', 'X', 'X', 'X' },
                          { 'X', 'X', 'X', 'X', 'X', 'X' },
                          { 'X', 'X', 'X', 'X', 'X', 'X' },
                          { 'X', 'X', 'X', 'X', 'X', 'X' },
                          { 'X', 'X', 'X', 'X', 'X', 'X' },
                          { 'X', 'X', 'X', 'X', 'X', 'X' } },
                          { { 'O', 'O', 'O', 'O', 'O', 'O' },
                          { 'O', 'O', 'O', 'O', 'O', 'O' },
                          { 'O', 'O', 'O', 'O', 'O', 'O' },
                          { 'O', 'O', 'O', 'O', 'O', 'O' },
                          { 'O', 'O', 'O', 'O', 'O', 'O' },
                          { 'O', 'O', 'O', 'O', 'O', 'O' } },
                          { '0', '0', '0', '0', '0', '0' },
                          { '0', '0', '0', '0', '0', '0' } };

    initialize_game(&game);

    while (!check_win(&game)) {
        handle_turn(&game, 0);
    }

    printf("Game over!\n");
    printf("Player %d won!\n", game.player1_won? 1 : 2);

    return 0;
}

void initialize_game(GameState* state) {
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            state->board[i][j] = '0';
            state->player1[i][j] = '0';
            state->player2[i][j] = '0';
        }
    }

    state->player1_won = false;
    state->player2_won = false;
}

void move_piece(GameState* state, Point from, Point to) {
    if (state->board[from.x][from.y] == 'X' || state->board[to.x][to.y] == 'X') {
        return;
    }

    state->board[from.x][from.y] = '0';
    state->board[to.x][to.y] = 'X';

    state->player1_won = check_win(state);
    state->player2_won = check_win(state);
}

bool check_win(GameState* state) {
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            if (state->board[i][j] == 'X' && i == 0 && j == 0) {
                return true;
            }

            if (state->board[i][j] == 'X' && i == 0) {
                return true;
            }

            if (state->board[i][j] == 'X' && j == 0) {
                return true;
            }

            if (state->board[i][j] == 'X' && i == MAX_BOARD_SIZE - 1) {
                return true;
            }

            if (state->board[i][j] == 'X' && j == MAX_BOARD_SIZE - 1) {
                return true;
            }

            if (state->board[i][j] == 'X' && i == 0 && j == 0) {
                return true;
            }

            if (state->board[i][j] == 'X' && i == 0 && j == MAX_BOARD_SIZE - 1) {
                return true;
            }

            if (state->board[i][j] == 'X' && i == MAX_BOARD_SIZE - 1 && j == 0) {
                return true;
            }

            if (state->board[i][j] == 'X' && i == MAX_BOARD_SIZE - 1 && j == MAX_BOARD_SIZE - 1) {
                return true;
            }
        }
    }

    return false;
}

void handle_turn(GameState* state, int player_index) {
    printf("Player %d's turn\n", player_index + 1);

    printf("Current board:\n");
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            printf("%c", state->board[i][j]);
        }
        printf("\n");
    }

    Point from;
    printf("Select a piece to move:\n");
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            if (state->board[i][j] == 'X') {
                from.x = i;
                from.y = j;
                break;
            }
        }
    }

    Point to;
    printf("Select a destination:\n");
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            if (state->board[i][j] == '0') {
                to.x = i;
                to.y = j;
                break;
            }
        }
    }

    move_piece(state, from, to);
}