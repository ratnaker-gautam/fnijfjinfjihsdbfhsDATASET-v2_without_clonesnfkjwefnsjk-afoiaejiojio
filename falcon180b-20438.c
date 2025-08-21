//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25
#define BLOCK_SIZE 2
#define BLOCK_COLOR 'X'
#define BALL_COLOR 'O'
#define PADDLE_COLOR '-'
#define PADDLE_SPEED 10
#define MAX_LIVES 3
#define MAX_SCORE 100

typedef struct {
    int x, y;
    int dx, dy;
    char color;
} Object;

Object ball, paddle;
char screen[SCREEN_HEIGHT][SCREEN_WIDTH];
int lives, score;

void init() {
    srand(time(NULL));
    ball.x = SCREEN_WIDTH / 2;
    ball.y = SCREEN_HEIGHT - 1;
    ball.dx = -PADDLE_SPEED;
    ball.dy = 0;
    ball.color = BALL_COLOR;

    paddle.x = SCREEN_WIDTH / 2 - 1;
    paddle.y = SCREEN_HEIGHT - 2;
    paddle.dx = 0;
    paddle.dy = 0;
    paddle.color = PADDLE_COLOR;

    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        for (int j = 0; j < SCREEN_WIDTH; j++) {
            screen[i][j] = BLOCK_COLOR;
        }
    }

    lives = MAX_LIVES;
    score = 0;
}

void draw() {
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        for (int j = 0; j < SCREEN_WIDTH; j++) {
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }
}

void move_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 0 || ball.x >= SCREEN_WIDTH - 1) {
        ball.dx = -ball.dx;
    }

    if (ball.y <= 0) {
        lives--;
        init();
    }
}

void move_paddle() {
    if (paddle.x + PADDLE_SPEED <= SCREEN_WIDTH - 2) {
        paddle.x += PADDLE_SPEED;
    }
}

void collision_detection() {
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x <= paddle.x + 2) {
        ball.dy = -ball.dy;
    }
}

void update_score(int points) {
    score += points;
    if (score >= MAX_SCORE) {
        lives = MAX_LIVES;
        score = 0;
        init();
    }
}

int main() {
    init();

    while (lives > 0) {
        draw();
        move_ball();
        move_paddle();
        collision_detection();

        usleep(100000); // Delay for smoother animation
    }

    printf("\nGame Over! Your score is: %d\n", score);
    return 0;
}