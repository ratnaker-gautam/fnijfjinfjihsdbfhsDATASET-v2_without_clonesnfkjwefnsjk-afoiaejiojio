//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <stdbool.h>

#define WIDTH  80
#define HEIGHT 25

typedef struct {
    int x, y;
    int dx, dy;
    int size;
    char c;
} Entity;

typedef struct {
    Entity ball;
    Entity paddle;
    int lives;
    int score;
    bool running;
} Game;

Game game;

void init_game() {
    game.ball.x = WIDTH / 2;
    game.ball.y = HEIGHT / 2;
    game.ball.dx = 1;
    game.ball.dy = 1;
    game.ball.size = 1;

    game.paddle.x = WIDTH / 2;
    game.paddle.y = HEIGHT - 1;
    game.paddle.dx = 0;
    game.paddle.dy = 0;
    game.paddle.size = 5;

    game.lives = 3;
    game.score = 0;
    game.running = true;
}

void draw() {
    system("clear");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("-");
            } else if (j == 0 || j == WIDTH - 1) {
                printf("|");
            } else if (i == game.ball.y && j == game.ball.x) {
                printf("o");
            } else if (i == game.paddle.y && j >= game.paddle.x && j < game.paddle.x + game.paddle.size) {
                printf("=");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("Lives: %d\n", game.lives);
    printf("Score: %d\n", game.score);
}

void update() {
    // Move the ball
    game.ball.x += game.ball.dx;
    game.ball.y += game.ball.dy;

    // Check for collisions with the walls
    if (game.ball.x <= 0 || game.ball.x >= WIDTH - 1) {
        game.ball.dx *= -1;
    }
    if (game.ball.y <= 0) {
        game.ball.dy *= -1;
    }

    // Check for collisions with the paddle
    if (game.ball.y == game.paddle.y && game.ball.x >= game.paddle.x && game.ball.x < game.paddle.x + game.paddle.size) {
        game.ball.dy *= -1;

        // Increase the score
        game.score += 10;
    }

    // Check for collisions with the bottom of the screen
    if (game.ball.y >= HEIGHT - 1) {
        game.lives--;
        if (game.lives <= 0) {
            game.running = false;
        } else {
            init_game();
        }
    }

    // Move the paddle
    game.paddle.x += game.paddle.dx;

    // Check for collisions with the walls
    if (game.paddle.x <= 0) {
        game.paddle.x = 0;
    }
    if (game.paddle.x >= WIDTH - game.paddle.size) {
        game.paddle.x = WIDTH - game.paddle.size;
    }
}

void input() {
    char c = getchar();

    switch (c) {
        case 'a':
            game.paddle.dx = -1;
            break;
        case 'd':
            game.paddle.dx = 1;
            break;
        case 'q':
            game.running = false;
            break;
    }
}

int main() {
    init_game();

    while (game.running) {
        draw();
        update();
        input();

        usleep(100000);
    }

    return 0;
}