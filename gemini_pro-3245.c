//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_WIDTH 4
#define PADDLE_HEIGHT 6
#define BALL_SIZE 2

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int score;
} Player;

typedef struct {
    Point pos;
    Point vel;
} Ball;

Player player1, player2;
Ball ball;

void init() {
    player1.pos.x = 1;
    player1.pos.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    player2.pos.x = WIDTH - PADDLE_WIDTH - 1;
    player2.pos.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ball.pos.x = WIDTH / 2;
    ball.pos.y = HEIGHT / 2;
    ball.vel.x = -1;
    ball.vel.y = 0;
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1) {
                printf("|");
            } else if (y == 0 || y == HEIGHT - 1) {
                printf("-");
            } else if (x == player1.pos.x && (y >= player1.pos.y && y < player1.pos.y + PADDLE_HEIGHT)) {
                printf("|");
            } else if (x == player2.pos.x && (y >= player2.pos.y && y < player2.pos.y + PADDLE_HEIGHT)) {
                printf("|");
            } else if (x == ball.pos.x && y == ball.pos.y) {
                printf("o");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Player 1: %d | Player 2: %d\n", player1.score, player2.score);
}

void update() {
    // Update ball position
    ball.pos.x += ball.vel.x;
    ball.pos.y += ball.vel.y;

    // Check for collisions
    if (ball.pos.x == 0) {
        player2.score++;
        init();
    } else if (ball.pos.x == WIDTH - 1) {
        player1.score++;
        init();
    } else if (ball.pos.y == 0 || ball.pos.y == HEIGHT - 1) {
        ball.vel.y *= -1;
    } else if (ball.pos.x == player1.pos.x + PADDLE_WIDTH && (ball.pos.y >= player1.pos.y && ball.pos.y < player1.pos.y + PADDLE_HEIGHT)) {
        ball.vel.x *= -1;
    } else if (ball.pos.x == player2.pos.x - BALL_SIZE && (ball.pos.y >= player2.pos.y && ball.pos.y < player2.pos.y + PADDLE_HEIGHT)) {
        ball.vel.x *= -1;
    }

    // Update AI opponent
    if (ball.pos.y < player2.pos.y + PADDLE_HEIGHT / 2) {
        player2.pos.y--;
    } else if (ball.pos.y > player2.pos.y + PADDLE_HEIGHT / 2) {
        player2.pos.y++;
    }
}

int main() {
    srand(time(NULL));
    init();
    while (1) {
        draw();
        update();
        usleep(100000);
    }
    return 0;
}