//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

struct point {
    int x;
    int y;
};

struct game_state {
    int score;
    struct point position;
    struct point target;
};

void init_game(struct game_state *state) {
    state->score = 0;
    state->position.x = WIDTH / 2;
    state->position.y = HEIGHT / 2;
    state->target.x = WIDTH / 2;
    state->target.y = HEIGHT / 2;
}

void move_up(struct game_state *state) {
    if (state->position.y > 0) {
        state->position.y -= 1;
    }
}

void move_down(struct game_state *state) {
    if (state->position.y < HEIGHT - 1) {
        state->position.y += 1;
    }
}

void move_left(struct game_state *state) {
    if (state->position.x > 0) {
        state->position.x -= 1;
    }
}

void move_right(struct game_state *state) {
    if (state->position.x < WIDTH - 1) {
        state->position.x += 1;
    }
}

void draw(struct game_state *state) {
    printf("   %d |", state->score);
    for (int i = 0; i < HEIGHT; i++) {
        printf(" %d ", state->position.y == i ? state->target.x : '.');
    }
    printf("\n");
}

void update_target(struct game_state *state) {
    int dir = get_direction();
    switch (dir) {
        case 1:
            state->target.x = state->position.x + 1;
            break;
        case 2:
            state->target.x = state->position.x - 1;
            break;
        case 4:
            state->target.y = state->position.y + 1;
            break;
        case 8:
            state->target.y = state->position.y - 1;
            break;
        default:
            break;
    }
}

int get_direction() {
    int dir = 0;
    switch (rand() % 8) {
        case 1:
            dir = 1;
            break;
        case 2:
            dir = 2;
            break;
        case 4:
            dir = 4;
            break;
        case 8:
            dir = 8;
            break;
        default:
            break;
    }
    return dir;
}

int main() {
    struct game_state state;
    init_game(&state);

    while (1) {
        draw(&state);
        update_target(&state);
        move_up(&state);
        move_down(&state);
        move_left(&state);
        move_right(&state);
        getchar();
    }
    return 0;
}