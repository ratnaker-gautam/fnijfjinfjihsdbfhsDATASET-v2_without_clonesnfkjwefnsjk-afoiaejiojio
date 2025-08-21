//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 5
#define BALL_SIZE 2

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point pos;
    int dx;
    int dy;
} Ball;

typedef struct {
    Point pos;
    int score;
} Paddle;

void draw_screen(Ball *ball, Paddle *player, Paddle *ai) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ball->pos.x && y == ball->pos.y) {
                printf("O");
            } else if (x >= player->pos.x && x < player->pos.x + PADDLE_WIDTH && y == player->pos.y) {
                printf("|");
            } else if (x >= ai->pos.x && x < ai->pos.x + PADDLE_WIDTH && y == ai->pos.y) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Player: %d | AI: %d\n", player->score, ai->score);
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->pos.x += ball->dx;
    ball->pos.y += ball->dy;

    // Check for collisions with the left and right walls
    if (ball->pos.x <= 0 || ball->pos.x >= WIDTH - 1) {
        ball->dx *= -1;
    }

    // Check for collisions with the top wall
    if (ball->pos.y <= 0) {
        ball->dy *= -1;
    }

    // Check for collisions with the bottom wall
    if (ball->pos.y >= HEIGHT - 1) {
        ball->dy *= -1;
    }

    // Check for collisions with the player's paddle
    if (ball->pos.x >= player->pos.x && ball->pos.x < player->pos.x + PADDLE_WIDTH && ball->pos.y == player->pos.y) {
        ball->dx *= -1;
        ball->dy += (rand() % 3) - 1;  // Add a bit of randomness to the ball's direction
        player->score++;
    }

    // Check for collisions with the AI's paddle
    if (ball->pos.x >= ai->pos.x && ball->pos.x < ai->pos.x + PADDLE_WIDTH && ball->pos.y == ai->pos.y) {
        ball->dx *= -1;
        ball->dy += (rand() % 3) - 1;  // Add a bit of randomness to the ball's direction
        ai->score++;
    }

    // Move the AI's paddle
    if (ball->pos.y < ai->pos.y) {
        ai->pos.y--;
    } else if (ball->pos.y > ai->pos.y) {
        ai->pos.y++;
    }
}

int main() {
    srand(time(NULL));

    Ball ball = { .pos = { .x = WIDTH / 2, .y = HEIGHT / 2 }, .dx = 1, .dy = 1 };
    Paddle player = { .pos = { .x = 0, .y = HEIGHT / 2 }, .score = 0 };
    Paddle ai = { .pos = { .x = WIDTH - PADDLE_WIDTH, .y = HEIGHT / 2 }, .score = 0 };

    while (1) {
        draw_screen(&ball, &player, &ai);
        update_ball(&ball, &player, &ai);

        // Check if either player has reached 10 points
        if (player.score >= 10 || ai.score >= 10) {
            break;
        }
    }

    if (player.score > ai.score) {
        printf("Player wins!\n");
    } else if (ai.score > player.score) {
        printf("AI wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}