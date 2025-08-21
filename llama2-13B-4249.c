//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
const int WIDTH = 640;
const int HEIGHT = 480;
const int BALL_SPEED = 5;
const int PADDLE_SPEED = 2;
const int GRAVITY = 10;

// Function prototypes
void init();
void update();
void draw();

// Structures and enums
typedef struct {
    int x;
    int y;
} Vector2;

enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

// Global variables
Vector2 ball;
Vector2 paddle;
int score = 0;

int main() {
    init();
    while (1) {
        update();
        draw();
    }
    return 0;
}

// Function to initialize the game
void init() {
    srand(time(NULL));
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    paddle.x = WIDTH / 2;
    paddle.y = HEIGHT - 50;
    score = 0;
}

// Function to update the game state
void update() {
    // Update ball position
    ball.x += BALL_SPEED;
    ball.y += GRAVITY;

    // Check for boundaries
    if (ball.x < 0 || ball.x >= WIDTH || ball.y < 0 || ball.y >= HEIGHT) {
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
    }

    // Update paddle position
    paddle.x += PADDLE_SPEED;

    // Check for collision with paddle
    if (ball.x + 10 <= paddle.x && ball.y + 10 >= paddle.y && ball.y <= paddle.y + 10) {
        ball.y = paddle.y + 10;
    }

    // Check for collision with top and bottom borders
    if (ball.y + 10 <= 0) {
        ball.y = 0;
    } else if (ball.y + 10 >= HEIGHT) {
        ball.y = HEIGHT - 10;
    }
}

// Function to draw the game
void draw() {
    // Clear the screen
    system("cls");

    // Draw the paddle
    printf("__________\n|         |");
    printf("|  %2d  |", paddle.x);
    printf("|_________|");

    // Draw the ball
    printf(" %2d", ball.x);
    printf(" %2d", ball.y);

    // Draw the score
    printf("Score: %d\n", score);
}