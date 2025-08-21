//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 600
#define HEIGHT 400
#define BALL_RADIUS 10
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point p1;
    Point p2;
} Paddle;

typedef struct {
    Point p1;
    Point p2;
} Ball;

typedef struct {
    Paddle paddle1;
    Paddle paddle2;
    Ball ball;
} Game;

void draw(Game *game);
void update(Game *game);
void movePaddle(Game *game, int paddle);

int main(void) {
    srand(time(NULL));
    Game game;
    game.paddle1.p1.x = 300;
    game.paddle1.p1.y = 200;
    game.paddle2.p2.x = 300;
    game.paddle2.p2.y = 200;
    game.ball.p1.x = WIDTH / 2;
    game.ball.p1.y = HEIGHT / 2;
    game.ball.p2.x = game.ball.p1.x - BALL_RADIUS;
    game.ball.p2.y = game.ball.p1.y - BALL_RADIUS;

    while (1) {
        draw(&game);
        update(&game);
        movePaddle(&game, 1);
        movePaddle(&game, 2);
        printf("Score: %d - %d\n", game.paddle1.p2.x, game.paddle2.p1.x);
        if (game.paddle1.p2.x >= 580 || game.paddle2.p1.x <= 0) {
            printf("Player 1 wins!\n");
            break;
        }
        if (game.paddle2.p1.x >= 580 || game.paddle1.p2.x <= 0) {
            printf("Player 2 wins!\n");
            break;
        }
        printf("Score: %d - %d\n", game.paddle1.p2.x, game.paddle2.p1.x);
    }

    return 0;
}

void draw(Game *game) {
    printf("Game:\n");
    printf("Paddle 1: (%d, %d)\n", game->paddle1.p1.x, game->paddle1.p1.y);
    printf("Paddle 2: (%d, %d)\n", game->paddle2.p2.x, game->paddle2.p2.y);
    printf("Ball: (%d, %d)\n", game->ball.p1.x, game->ball.p1.y);
    printf("Score: %d - %d\n", game->paddle1.p2.x, game->paddle2.p1.x);
}

void update(Game *game) {
    game->ball.p1.x += 2;
    game->ball.p2.x -= 2;
    if (game->ball.p1.x <= BALL_RADIUS) {
        game->ball.p1.x = BALL_RADIUS;
        game->ball.p1.y -= 2;
        game->ball.p2.y += 2;
    }
    else if (game->ball.p1.x >= WIDTH - BALL_RADIUS) {
        game->ball.p1.x = WIDTH - BALL_RADIUS;
        game->ball.p1.y += 2;
        game->ball.p2.y -= 2;
    }
    else if (game->ball.p2.x <= BALL_RADIUS) {
        game->ball.p2.x = BALL_RADIUS;
        game->ball.p2.y += 2;
        game->ball.p1.y -= 2;
    }
    else if (game->ball.p2.x >= WIDTH - BALL_RADIUS) {
        game->ball.p2.x = WIDTH - BALL_RADIUS;
        game->ball.p2.y -= 2;
        game->ball.p1.y += 2;
    }
    else if (game->ball.p1.y <= BALL_RADIUS) {
        game->ball.p1.y = BALL_RADIUS;
        game->ball.p1.x += 2;
        game->ball.p2.x -= 2;
    }
    else if (game->ball.p1.y >= HEIGHT - BALL_RADIUS) {
        game->ball.p1.y = HEIGHT - BALL_RADIUS;
        game->ball.p1.x -= 2;
        game->ball.p2.x += 2;
    }
    else if (game->ball.p2.y <= BALL_RADIUS) {
        game->ball.p2.y = BALL_RADIUS;
        game->ball.p2.x += 2;
        game->ball.p1.x -= 2;
    }
    else if (game->ball.p2.y >= HEIGHT - BALL_RADIUS) {
        game->ball.p2.y = HEIGHT - BALL_RADIUS;
        game->ball.p2.x -= 2;
        game->ball.p1.x += 2;
    }
}

void movePaddle(Game *game, int paddle) {
    if (game->paddle1.p1.x <= 0) {
        game->paddle1.p1.x = 0;
    }
    if (game->paddle1.p1.x >= WIDTH - PADDLE_WIDTH) {
        game->paddle1.p1.x = WIDTH - PADDLE_WIDTH;
    }
    if (game->paddle2.p2.x <= 0) {
        game->paddle2.p2.x = 0;
    }
    if (game->paddle2.p2.x >= WIDTH - PADDLE_WIDTH) {
        game->paddle2.p2.x = WIDTH - PADDLE_WIDTH;
    }
}