//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WIDTH 500
#define HEIGHT 400
#define SPEED 5
#define BALL_RADIUS 10
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100

#define SCORE_WIDTH 100
#define SCORE_HEIGHT 30
#define SCORE_X_OFFSET 30
#define SCORE_Y_OFFSET 50

int paddle_x = (WIDTH / 2) - (PADDLE_WIDTH / 2);
int paddle_y = HEIGHT - PADDLE_HEIGHT;

int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2;

int score_x = WIDTH - SCORE_WIDTH;
int score_y = SCORE_Y_OFFSET;

int score1 = 0;
int score2 = 0;

int move_paddle_up() {
    if (paddle_y > 0) {
        paddle_y -= SPEED;
    }
    return 0;
}

int move_paddle_down() {
    if (paddle_y < HEIGHT - PADDLE_HEIGHT) {
        paddle_y += SPEED;
    }
    return 0;
}

int move_ball_left() {
    if (ball_x > BALL_RADIUS) {
        ball_x -= SPEED;
    }
    return 0;
}

int move_ball_right() {
    if (ball_x < WIDTH - BALL_RADIUS) {
        ball_x += SPEED;
    }
    return 0;
}

int move_ball_up() {
    if (ball_y > BALL_RADIUS) {
        ball_y -= SPEED;
    }
    return 0;
}

int move_ball_down() {
    if (ball_y < HEIGHT - BALL_RADIUS) {
        ball_y += SPEED;
    }
    return 0;
}

int main() {
    srand(time(NULL));

    // Initialize paddles
    move_paddle_up();
    move_paddle_down();

    // Initialize ball
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;

    // Initialize scores
    score1 = 0;
    score2 = 0;

    while (1) {
        // Clear the screen
        system("clear");

        // Draw the paddles
        printf("Paddle 1: (%d, %d)\n", paddle_x, paddle_y);
        printf("Paddle 2: (%d, %d)\n", paddle_x + PADDLE_WIDTH, paddle_y);

        // Draw the ball
        printf("Ball: (%d, %d)\n", ball_x, ball_y);

        // Draw the score
        printf("Score: %d - %d\n", score1, score2);

        // Check for collisions
        if (ball_x < BALL_RADIUS + PADDLE_WIDTH) {
            if (abs(ball_x - paddle_x) < BALL_RADIUS) {
                move_ball_up();
            }
        }
        else if (ball_x > WIDTH - BALL_RADIUS - PADDLE_WIDTH) {
            if (abs(ball_x - paddle_x + PADDLE_WIDTH) < BALL_RADIUS) {
                move_ball_left();
            }
        }
        else if (ball_y < BALL_RADIUS + PADDLE_HEIGHT) {
            if (abs(ball_y - paddle_y) < BALL_RADIUS) {
                move_ball_down();
            }
        }
        else if (ball_y > HEIGHT - BALL_RADIUS - PADDLE_HEIGHT) {
            if (abs(ball_y - paddle_y + PADDLE_HEIGHT) < BALL_RADIUS) {
                move_ball_right();
            }
        }

        // Check if ball hits the top or bottom of the screen
        if (ball_y <= BALL_RADIUS || ball_y >= HEIGHT - BALL_RADIUS) {
            move_ball_up();
        }
        else if (ball_x <= BALL_RADIUS || ball_x >= WIDTH - BALL_RADIUS) {
            move_ball_left();
        }

        // Move the paddles based on user input
        if (getchar() == 'w') {
            move_paddle_up();
        }
        else if (getchar() =='s') {
            move_paddle_down();
        }

        // Check if ball hits the paddles
        if (ball_x > paddle_x && ball_x < paddle_x + PADDLE_WIDTH && ball_y > paddle_y && ball_y < paddle_y + PADDLE_HEIGHT) {
            if (ball_x > paddle_x + BALL_RADIUS) {
                score2 += 1;
            }
            else {
                score1 += 1;
            }
            printf("Ball %d hit the paddle, score changed to %d - %d\n", 1, score1, score2);
            move_ball_right();
        }

        // Check if the ball hits the bottom of the screen
        if (ball_y >= HEIGHT - BALL_RADIUS) {
            printf("Ball %d hit the bottom of the screen, score changed to %d - %d\n", 1, score1, score2);
            move_ball_left();
        }

        // Check if the ball hits the top of the screen
        if (ball_y <= BALL_RADIUS) {
            printf("Ball %d hit the top of the screen, score changed to %d - %d\n", 1, score1, score2);
            move_ball_right();
        }

        // Check if the ball hits the left or right side of the screen
        if (ball_x <= BALL_RADIUS) {
            printf("Ball %d hit the left side of the screen, score changed to %d - %d\n", 1, score1, score2);
            move_ball_left();
        }
        else if (ball_x >= WIDTH - BALL_RADIUS) {
            printf("Ball %d hit the right side of the screen, score changed to %d - %d\n", 1, score1, score2);
            move_ball_left();
        }

        // Sleep for 10 milliseconds
        usleep(100000);
    }

    return 0;
}