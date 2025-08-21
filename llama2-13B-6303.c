//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

struct game_state {
    int row, col;
    char game_board[WIDTH][HEIGHT];
};

void init_game_state(struct game_state *state) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            state->game_board[i][j] = '-';
        }
    }
}

void print_game_board(struct game_state *state) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", state->game_board[i][j]);
        }
        printf("\n");
    }
}

void handle_user_input(struct game_state *state, char input) {
    if (input == 'U') {
        state->row -= 3;
    } else if (input == 'D') {
        state->row += 3;
    } else if (input == 'L') {
        state->col -= 3;
    } else if (input == 'R') {
        state->col += 3;
    } else if (input == 'A') {
        state->game_board[state->row][state->col] = 'X';
    } else if (input == 'E') {
        state->game_board[state->row][state->col] = 'O';
    }
}

void game_loop(struct game_state *state) {
    print_game_board(state);
    char input = getchar();
    handle_user_input(state, input);
}

int main() {
    struct game_state state;
    init_game_state(&state);

    while (1) {
        game_loop(&state);
    }

    return 0;
}