//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

struct game_state {
    int x, y;
    char direction;
};

struct game_state init_game_state() {
    struct game_state state;
    state.x = WIDTH / 2;
    state.y = HEIGHT / 2;
    state.direction = 'N';
    return state;
}

void update_game_state(struct game_state *state) {
    if (state->direction == 'N') {
        state->y -= 2;
    } else if (state->direction == 'S') {
        state->y += 2;
    } else if (state->direction == 'E') {
        state->x += 2;
    } else if (state->direction == 'W') {
        state->x -= 2;
    }

    if (state->x < 0 || state->x >= WIDTH || state->y < 0 || state->y >= HEIGHT) {
        state->direction = 'S';
    }
}

void draw_game_state(struct game_state *state) {
    char direction_char = state->direction;
    printf("You are at (%d, %d) facing %c\n", state->x, state->y, direction_char);
}

void handle_input(struct game_state *state, char input) {
    switch (input) {
        case 'N':
            state->direction = 'N';
            break;
        case 'S':
            state->direction = 'S';
            break;
        case 'E':
            state->direction = 'E';
            break;
        case 'W':
            state->direction = 'W';
            break;
        default:
            printf("Invalid input. Please enter a direction (N, S, E, or W).\n");
            break;
    }
}

int main() {
    struct game_state state = init_game_state();

    while (1) {
        update_game_state(&state);
        draw_game_state(&state);
        handle_input(&state, getchar());
    }

    return 0;
}