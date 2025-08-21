//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 3
#define BALL_SIZE 2

typedef struct {
    int x, y;
} Vec2;

typedef struct {
    Vec2 pos, vel;
    int score;
} Player;

typedef struct {
    Vec2 pos, vel;
    int size;
} Ball;

typedef struct {
    Player player1, player2;
    Ball ball;
} GameState;

void init_game(GameState *state) {
    state->player1.pos = (Vec2){10, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    state->player1.vel = (Vec2){0, 0};
    state->player1.score = 0;

    state->player2.pos = (Vec2){WIDTH - 10 - PADDLE_WIDTH, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    state->player2.vel = (Vec2){0, 0};
    state->player2.score = 0;

    state->ball.pos = (Vec2){WIDTH / 2, HEIGHT / 2};
    state->ball.vel = (Vec2){-1, 1};
    state->ball.size = BALL_SIZE;
}

void draw_game(GameState *state) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("#");
            } else if (j == 0 || j == WIDTH - 1) {
                printf("|");
            } else if (i == state->player1.pos.y && j >= state->player1.pos.x && j < state->player1.pos.x + PADDLE_WIDTH) {
                printf("|");
            } else if (i == state->player2.pos.y && j >= state->player2.pos.x && j < state->player2.pos.x + PADDLE_WIDTH) {
                printf("|");
            } else if (i >= state->ball.pos.y - state->ball.size / 2 && i <= state->ball.pos.y + state->ball.size / 2 &&
                       j >= state->ball.pos.x - state->ball.size / 2 && j <= state->ball.pos.x + state->ball.size / 2) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("Player 1 score: %d\n", state->player1.score);
    printf("Player 2 score: %d\n", state->player2.score);
}

void update_game(GameState *state) {
    // Update player positions
    state->player1.pos.y += state->player1.vel.y;
    state->player2.pos.y += state->player2.vel.y;

    // Keep players within the screen
    if (state->player1.pos.y < 0) {
        state->player1.pos.y = 0;
    } else if (state->player1.pos.y > HEIGHT - PADDLE_HEIGHT) {
        state->player1.pos.y = HEIGHT - PADDLE_HEIGHT;
    }

    if (state->player2.pos.y < 0) {
        state->player2.pos.y = 0;
    } else if (state->player2.pos.y > HEIGHT - PADDLE_HEIGHT) {
        state->player2.pos.y = HEIGHT - PADDLE_HEIGHT;
    }

    // Update ball position
    state->ball.pos.x += state->ball.vel.x;
    state->ball.pos.y += state->ball.vel.y;

    // Handle ball collisions with walls
    if (state->ball.pos.x < 0 || state->ball.pos.x > WIDTH) {
        state->ball.vel.x *= -1;
    }

    if (state->ball.pos.y < 0 || state->ball.pos.y > HEIGHT) {
        state->ball.vel.y *= -1;
    }

    // Handle ball collisions with paddles
    if (state->ball.pos.x <= state->player1.pos.x + PADDLE_WIDTH &&
        state->ball.pos.y >= state->player1.pos.y && state->ball.pos.y <= state->player1.pos.y + PADDLE_HEIGHT) {
        state->ball.vel.x *= -1;
    }

    if (state->ball.pos.x >= state->player2.pos.x - state->ball.size &&
        state->ball.pos.y >= state->player2.pos.y && state->ball.pos.y <= state->player2.pos.y + PADDLE_HEIGHT) {
        state->ball.vel.x *= -1;
    }

    // Handle AI opponent
    if (state->ball.pos.x > WIDTH / 2) {
        if (state->ball.pos.y > state->player2.pos.y + PADDLE_HEIGHT / 2) {
            state->player2.vel.y = 1;
        } else if (state->ball.pos.y < state->player2.pos.y + PADDLE_HEIGHT / 2) {
            state->player2.vel.y = -1;
        } else {
            state->player2.vel.y = 0;
        }
    }

    // Handle scoring
    if (state->ball.pos.x < 0) {
        state->player2.score++;
        init_game(state);
    } else if (state->ball.pos.x > WIDTH) {
        state->player1.score++;
        init_game(state);
    }
}

int main() {
    GameState state;
    init_game(&state);

    while (1) {
        // Handle input
        char input = getchar();
        if (input == 'w') {
            state.player1.vel.y = -1;
        } else if (input == 's') {
            state.player1.vel.y = 1;
        } else if (input == 'q') {
            break;
        }

        // Update game state
        update_game(&state);

        // Draw game state
        draw_game(&state);
    }

    return 0;
}