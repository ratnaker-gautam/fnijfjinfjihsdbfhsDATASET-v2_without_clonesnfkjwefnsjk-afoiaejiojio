//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 3
#define BALL_SIZE 1

typedef struct {
    int x, y;
} Point;

Point ball, paddle1, paddle2;
int ball_dx, ball_dy;
int score1, score2;

void init_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    paddle1.x = 5;
    paddle1.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    paddle2.x = WIDTH - PADDLE_WIDTH - 5;
    paddle2.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ball_dx = 1;
    ball_dy = 1;
    score1 = 0;
    score2 = 0;
}

void draw_game() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("#");
            } else if (j == 0 || j == WIDTH - 1) {
                printf("|");
            } else if (i == paddle1.y && j >= paddle1.x && j < paddle1.x + PADDLE_WIDTH) {
                printf("|");
            } else if (i == paddle2.y && j >= paddle2.x && j < paddle2.x + PADDLE_WIDTH) {
                printf("|");
            } else if (i == ball.y && j == ball.x) {
                printf("o");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Score: %d - %d\n", score1, score2);
}

void update_game() {
    // Update ball position
    ball.x += ball_dx;
    ball.y += ball_dy;

    // Check for collisions with walls
    if (ball.x < 0 || ball.x > WIDTH - 1) {
        ball_dx *= -1;
    }
    if (ball.y < 0 || ball.y > HEIGHT - 1) {
        ball_dy *= -1;
    }

    // Check for collisions with paddles
    if (ball.x == paddle1.x + PADDLE_WIDTH && ball.y >= paddle1.y && ball.y < paddle1.y + PADDLE_HEIGHT) {
        ball_dx *= -1;
    }
    if (ball.x == paddle2.x - 1 && ball.y >= paddle2.y && ball.y < paddle2.y + PADDLE_HEIGHT) {
        ball_dx *= -1;
    }

    // Check for a goal
    if (ball.x == 0) {
        score2++;
        init_game();
    } else if (ball.x == WIDTH - 1) {
        score1++;
        init_game();
    }

    // Update paddle positions
    // AI opponent
    if (paddle2.y + PADDLE_HEIGHT / 2 < ball.y) {
        paddle2.y++;
    } else if (paddle2.y + PADDLE_HEIGHT / 2 > ball.y) {
        paddle2.y--;
    }
}

int main() {
    init_game();
    while (1) {
        // Handle input
        char input = getchar();
        if (input == 'w' && paddle1.y > 0) {
            paddle1.y--;
        } else if (input == 's' && paddle1.y + PADDLE_HEIGHT < HEIGHT - 1) {
            paddle1.y++;
        }

        // Update the game
        update_game();

        // Draw the game
        draw_game();

        // Sleep for a bit
        usleep(100000);
    }
    return 0;
}