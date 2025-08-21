//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The ball
typedef struct {
    int x, y;
    int dx, dy;
} Ball;

// The player paddles
typedef struct {
    int x, y;
    int w, h;
} Paddle;

// The game state
typedef struct {
    Ball ball;
    Paddle player1;
    Paddle player2;
    int score1;
    int score2;
} GameState;

// Initialize the game state
void initGameState(GameState *state) {
    // Initialize the ball
    state->ball.x = WIDTH / 2;
    state->ball.y = HEIGHT / 2;
    state->ball.dx = 1;
    state->ball.dy = 1;

    // Initialize the player paddles
    state->player1.x = 1;
    state->player1.y = HEIGHT / 2 - 2;
    state->player1.w = 1;
    state->player1.h = 5;

    state->player2.x = WIDTH - 2;
    state->player2.y = HEIGHT / 2 - 2;
    state->player2.w = 1;
    state->player2.h = 5;

    // Initialize the score
    state->score1 = 0;
    state->score2 = 0;
}

// Update the game state
void updateGameState(GameState *state) {
    // Update the ball's position
    state->ball.x += state->ball.dx;
    state->ball.y += state->ball.dy;

    // Check if the ball has hit a wall
    if (state->ball.x < 0 || state->ball.x > WIDTH) {
        state->ball.dx *= -1;
    }
    if (state->ball.y < 0 || state->ball.y > HEIGHT) {
        state->ball.dy *= -1;
    }

    // Check if the ball has hit a paddle
    if (state->ball.x == state->player1.x + state->player1.w &&
        state->ball.y >= state->player1.y && state->ball.y <= state->player1.y + state->player1.h) {
        state->ball.dx *= -1;
    }
    if (state->ball.x == state->player2.x - state->player2.w &&
        state->ball.y >= state->player2.y && state->ball.y <= state->player2.y + state->player2.h) {
        state->ball.dx *= -1;
    }

    // Check if the ball has gone off the screen
    if (state->ball.x < 0) {
        state->score2++;
        initGameState(state);
    }
    if (state->ball.x > WIDTH) {
        state->score1++;
        initGameState(state);
    }

    // Move the player paddles
    if (state->player1.y > 0 && state->player1.y + state->player1.h < HEIGHT) {
        state->player1.y += (state->ball.y - (state->player1.y + state->player1.h / 2)) / 10;
    }
    if (state->player2.y > 0 && state->player2.y + state->player2.h < HEIGHT) {
        state->player2.y += (state->ball.y - (state->player2.y + state->player2.h / 2)) / 10;
    }
}

// Draw the game state
void drawGameState(GameState *state) {
    // Clear the screen
    system("clear");

    // Draw the walls
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");
    for (int i = 0; i < HEIGHT - 2; i++) {
        printf("#");
        for (int j = 0; j < WIDTH - 2; j++) {
            printf(" ");
        }
        printf("#\n");
    }
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");

    // Draw the ball
    printf("O");

    // Draw the player paddles
    printf("\n");
    for (int i = 0; i < state->player1.y; i++) {
        printf(" ");
    }
    for (int i = 0; i < state->player1.h; i++) {
        printf("|");
    }
    for (int i = 0; i < HEIGHT - state->player1.y - state->player1.h; i++) {
        printf(" ");
    }

    printf("   ");

    for (int i = 0; i < state->player2.y; i++) {
        printf(" ");
    }
    for (int i = 0; i < state->player2.h; i++) {
        printf("|");
    }
    for (int i = 0; i < HEIGHT - state->player2.y - state->player2.h; i++) {
        printf(" ");
    }
    printf("\n");

    // Draw the score
    printf("Player 1: %d  Player 2: %d\n", state->score1, state->score2);
}

// Get the player's input
void getInput(GameState *state) {
    char c = getchar();
    switch (c) {
        case 'w':
            if (state->player1.y > 0) {
                state->player1.y--;
            }
            break;
        case 's':
            if (state->player1.y + state->player1.h < HEIGHT) {
                state->player1.y++;
            }
            break;
    }
}

// Main game loop
int main() {
    // Initialize the game state
    GameState state;
    initGameState(&state);

    // Main game loop
    while (1) {
        // Get the player's input
        getInput(&state);

        // Update the game state
        updateGameState(&state);

        // Draw the game state
        drawGameState(&state);
    }

    return 0;
}