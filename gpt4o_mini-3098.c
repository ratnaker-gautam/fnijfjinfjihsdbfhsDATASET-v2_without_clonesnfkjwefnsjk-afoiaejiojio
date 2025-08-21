//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
    int dirX, dirY; // Direction of the ball
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initGame(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dirX = BALL_SPEED;
    ball->dirY = BALL_SPEED;

    player->x = 1; // Left paddle
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ai->x = WIDTH - 2; // Right paddle
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void drawGame(Ball *ball, Paddle *player, Paddle *ai) {
    clear();
    mvprintw(ball->y, ball->x, "O");
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(player->y + i, player->x, "|");
        mvprintw(ai->y + i, ai->x, "|");
    }
    refresh();
}

void moveBall(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dirX;
    ball->y += ball->dirY;

    // Bounce off the top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dirY *= -1;
    }

    // Check collision with paddles
    if ((ball->x == player->x + 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) ||
        (ball->x == ai->x - 1 && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT)) {
        ball->dirX *= -1;
    }
}

void moveAI(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        if (ai->y > 0) {
            ai->y -= 1; // Move up
        }
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT) {
            ai->y += 1; // Move down
        }
    }
}

int main() {
    initscr(); // Start the ncurses mode
    noecho(); // Do not echo input
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys capturing
    curs_set(0); // Hide the cursor

    Ball ball;
    Paddle player, ai;
    initGame(&ball, &player, &ai);

    while (1) {
        // Draw the game
        drawGame(&ball, &player, &ai);

        // Move the ball
        moveBall(&ball, &player, &ai);

        // Move AI paddle
        moveAI(&ball, &ai);

        // Player control (up and down)
        int ch = getch();
        if (ch == KEY_UP && player.y > 0) {
            player.y -= 1;
        } else if (ch == KEY_DOWN && player.y < HEIGHT - PADDLE_HEIGHT) {
            player.y += 1;
        }

        usleep(100000); // Delay for a while
    }

    endwin(); // End ncurses mode
    return 0;
}