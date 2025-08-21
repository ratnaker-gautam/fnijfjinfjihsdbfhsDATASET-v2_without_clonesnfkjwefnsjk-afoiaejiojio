//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BALL_SPEED 2

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
    int width, height;
} Brick;

Brick bricks[100];
int num_bricks = 0;
Ball ball;

void init_game() {
    // Initialize the ball
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 3;
    ball.dx = BALL_SPEED;
    ball.dy = -BALL_SPEED;

    // Initialize the bricks
    for (int i = 0; i < 100; i++) {
        bricks[i].x = (i % 10) * 8;
        bricks[i].y = (i / 10) * 2;
        bricks[i].width = 8;
        bricks[i].height = 2;
    }

    num_bricks = 100;
}

void draw_game() {
    // Clear the screen
    printf("\033[2J");

    // Draw the bricks
    for (int i = 0; i < num_bricks; i++) {
        Brick brick = bricks[i];
        for (int y = 0; y < brick.height; y++) {
            for (int x = 0; x < brick.width; x++) {
                printf("█");
            }
            printf("\n");
        }
    }

    // Draw the ball
    printf("O\n");
}

void update_game() {
    // Update the ball's position
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Check if the ball has hit the left or right wall
    if (ball.x <= 0 || ball.x >= WIDTH) {
        ball.dx *= -1;
    }

    // Check if the ball has hit the top wall
    if (ball.y <= 0) {
        ball.dy *= -1;
    }

    // Check if the ball has hit the bottom wall
    if (ball.y >= HEIGHT) {
        // Lose the game
        printf("Game Over!\n");
        exit(0);
    }

    // Check if the ball has hit a brick
    for (int i = 0; i < num_bricks; i++) {
        Brick brick = bricks[i];
        if (ball.x >= brick.x && ball.x <= brick.x + brick.width &&
            ball.y >= brick.y && ball.y <= brick.y + brick.height) {
            // Hit the brick
            ball.dy *= -1;
            num_bricks--;
            for (int j = i; j < num_bricks; j++) {
                bricks[j] = bricks[j + 1];
            }
        }
    }
}

int main() {
    init_game();

    while (num_bricks > 0) {
        draw_game();
        update_game();
    }

    printf("You win!\n");

    return 0;
}