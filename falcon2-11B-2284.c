//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Global constants
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 80
#define PADDLE_SPEED 2
#define BALL_WIDTH 10
#define BALL_HEIGHT 10
#define BALL_SPEED 2

// Global variables
int ball_x, ball_y;
int paddle_x, paddle_y;
int score1, score2;
int game_over;

// Function prototypes
void move_paddle(int);
void move_ball(int);
int check_paddle_collision(int);
int check_ball_collision(int);
void display_score(int, int);
void display_paddle(int, int, int, int);
void display_ball(int, int);
void display_game_over();

// Main function
int main() {
    // Initialize game state
    score1 = 0;
    score2 = 0;
    game_over = 0;

    // Main game loop
    while (!game_over) {
        // Move the paddle
        move_paddle(0);

        // Move the ball
        move_ball(1);

        // Check for ball collision with paddle
        if (check_paddle_collision(0)) {
            move_ball(0);
        }

        // Check for ball collision with left or right wall
        if (check_ball_collision(-1)) {
            move_ball(0);
        }

        // Check for ball collision with top or bottom wall
        if (check_ball_collision(1)) {
            move_ball(0);
        }

        // Check for ball collision with right or left wall
        if (check_ball_collision(0)) {
            move_ball(0);
        }

        // Display the game state
        display_score(score1, score2);
        display_paddle(paddle_x, paddle_y, PADDLE_WIDTH, PADDLE_HEIGHT);
        display_ball(ball_x, ball_y);
        printf("Score: %d - %d\n", score1, score2);

        // Check for game over
        if (score1 == 5 || score2 == 5) {
            game_over = 1;
        }
    }

    // Display game over
    display_game_over();

    return 0;
}

// Function definitions

void move_paddle(int direction) {
    // Move the paddle up or down based on the direction input
    if (direction == 1) {
        paddle_y += PADDLE_SPEED;
    } else if (direction == -1) {
        paddle_y -= PADDLE_SPEED;
    }
}

void move_ball(int direction) {
    // Move the ball up or down based on the direction input
    if (direction == 1) {
        ball_y += BALL_SPEED;
    } else if (direction == -1) {
        ball_y -= BALL_SPEED;
    }

    // Check for ball collision with paddle
    if (check_paddle_collision(0)) {
        move_ball(0);
    }
}

int check_paddle_collision(int paddle_direction) {
    // Check if the ball collides with the paddle
    if (ball_x < paddle_x + PADDLE_WIDTH && ball_x + BALL_WIDTH > paddle_x &&
        ball_y < paddle_y + PADDLE_HEIGHT && ball_y + BALL_HEIGHT > paddle_y + 1) {
        return 1;
    }

    return 0;
}

int check_ball_collision(int direction) {
    // Check if the ball collides with the left or right wall
    if (ball_x + BALL_WIDTH > 80 && direction == 1) {
        return 1;
    }

    if (ball_x < 0 && direction == -1) {
        return 1;
    }

    // Check if the ball collides with the top or bottom wall
    if (ball_y + BALL_HEIGHT > 80 && direction == 1) {
        return 1;
    }

    if (ball_y < 0 && direction == -1) {
        return 1;
    }

    return 0;
}

void display_score(int score1, int score2) {
    // Display the score
    printf("Score: %d - %d\n", score1, score2);
}

void display_paddle(int paddle_x, int paddle_y, int paddle_width, int paddle_height) {
    // Display the paddle
    printf("|");
    for (int i = 0; i < paddle_width; i++) {
        printf("---");
    }
    printf("|\n");
    for (int i = 0; i < paddle_height; i++) {
        printf("|");
        for (int j = 0; j < paddle_width; j++) {
            printf("---");
        }
        printf("|\n");
    }
}

void display_ball(int ball_x, int ball_y) {
    // Display the ball
    printf("|");
    for (int i = 0; i < BALL_WIDTH; i++) {
        printf("---");
    }
    printf("|\n");
    for (int i = 0; i < BALL_HEIGHT; i++) {
        printf("|");
        for (int j = 0; j < BALL_WIDTH; j++) {
            printf("---");
        }
        printf("|\n");
    }
}

void display_game_over() {
    // Display the game over message
    printf("Game over! Score: %d - %d\n", score1, score2);
}