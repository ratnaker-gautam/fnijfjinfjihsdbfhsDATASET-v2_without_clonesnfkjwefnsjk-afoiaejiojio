//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 5
#define BALL_SIZE 1

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point pos;
    int width;
    int height;
    int vel_x;
    int vel_y;
} Paddle;

typedef struct {
    Point pos;
    int size;
    int vel_x;
    int vel_y;
} Ball;

Paddle player_paddle;
Paddle ai_paddle;
Ball ball;

bool running = true;
bool paused = false;

void init() {
    // Initialize the player paddle
    player_paddle.pos.x = 10;
    player_paddle.pos.y = HEIGHT / 2 - PADDLE_WIDTH / 2;
    player_paddle.width = PADDLE_WIDTH;
    player_paddle.height = PADDLE_WIDTH;
    player_paddle.vel_x = 0;
    player_paddle.vel_y = 0;

    // Initialize the AI paddle
    ai_paddle.pos.x = WIDTH - 10 - PADDLE_WIDTH;
    ai_paddle.pos.y = HEIGHT / 2 - PADDLE_WIDTH / 2;
    ai_paddle.width = PADDLE_WIDTH;
    ai_paddle.height = PADDLE_WIDTH;
    ai_paddle.vel_x = 0;
    ai_paddle.vel_y = 0;

    // Initialize the ball
    ball.pos.x = WIDTH / 2;
    ball.pos.y = HEIGHT / 2;
    ball.size = BALL_SIZE;
    ball.vel_x = 2;
    ball.vel_y = 2;

    // Initialize the game state
    running = true;
    paused = false;
}

void render() {
    // Clear the screen
    printf("\033[2J");

    // Draw the walls
    for (int i = 0; i < HEIGHT; i++) {
        printf("|");
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("-");
            } else if (j == 0 || j == WIDTH - 1) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }

    // Draw the paddles
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        printf("|");
        for (int j = 0; j < WIDTH; j++) {
            if (j == player_paddle.pos.x && i >= player_paddle.pos.y && i < player_paddle.pos.y + PADDLE_WIDTH) {
                printf("=");
            } else if (j == ai_paddle.pos.x && i >= ai_paddle.pos.y && i < ai_paddle.pos.y + PADDLE_WIDTH) {
                printf("=");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }

    // Draw the ball
    for (int i = 0; i < BALL_SIZE; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == ball.pos.x && i == ball.pos.y) {
                printf("o");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update() {
    // Update the player paddle
    if (!paused) {
        player_paddle.pos.y += player_paddle.vel_y;
        if (player_paddle.pos.y < 0) {
            player_paddle.pos.y = 0;
        } else if (player_paddle.pos.y + PADDLE_WIDTH > HEIGHT) {
            player_paddle.pos.y = HEIGHT - PADDLE_WIDTH;
        }
    }

    // Update the AI paddle
    if (!paused) {
        if (ai_paddle.pos.y + PADDLE_WIDTH / 2 < ball.pos.y) {
            ai_paddle.vel_y = 1;
        } else if (ai_paddle.pos.y + PADDLE_WIDTH / 2 > ball.pos.y) {
            ai_paddle.vel_y = -1;
        } else {
            ai_paddle.vel_y = 0;
        }
        ai_paddle.pos.y += ai_paddle.vel_y;
        if (ai_paddle.pos.y < 0) {
            ai_paddle.pos.y = 0;
        } else if (ai_paddle.pos.y + PADDLE_WIDTH > HEIGHT) {
            ai_paddle.pos.y = HEIGHT - PADDLE_WIDTH;
        }
    }

    // Update the ball
    ball.pos.x += ball.vel_x;
    ball.pos.y += ball.vel_y;

    // Check if the ball has hit the walls
    if (ball.pos.x <= 0 || ball.pos.x >= WIDTH - 1) {
        ball.vel_x *= -1;
    }
    if (ball.pos.y <= 0 || ball.pos.y >= HEIGHT - 1) {
        ball.vel_y *= -1;
    }

    // Check if the ball has hit the paddles
    if (ball.pos.x == player_paddle.pos.x + PADDLE_WIDTH && ball.pos.y >= player_paddle.pos.y && ball.pos.y < player_paddle.pos.y + PADDLE_WIDTH) {
        ball.vel_x *= -1;
    }
    if (ball.pos.x == ai_paddle.pos.x - 1 && ball.pos.y >= ai_paddle.pos.y && ball.pos.y < ai_paddle.pos.y + PADDLE_WIDTH) {
        ball.vel_x *= -1;
    }

    // Check if the ball has gone out of bounds
    if (ball.pos.x < 0 || ball.pos.x > WIDTH) {
        running = false;
    }
}

void input() {
    char input = getchar();
    switch (input) {
    case 'w':
        player_paddle.vel_y = -1;
        break;
    case 's':
        player_paddle.vel_y = 1;
        break;
    case 'p':
        paused = !paused;
        break;
    case 'q':
        running = false;
        break;
    }
}

int main() {
    // Initialize the game
    init();

    // Main game loop
    while (running) {
        // Handle input
        input();

        // Update the game state
        update();

        // Render the game
        render();
    }

    // Game over
    printf("Game Over!\n");

    return 0;
}