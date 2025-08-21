//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y, score;
} Paddle;

typedef struct {
    int x, y, velocityX, velocityY;
} Ball;

void drawBorder() {
    for (int i = 0; i <= HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH - 1, "#");
    }
    for (int j = 0; j < WIDTH; j++) {
        mvprintw(0, j, "#");
        mvprintw(HEIGHT, j, "#");
    }
}

void initialize(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1;
    player->y = HEIGHT / 2;
    player->score = 0;

    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2;
    ai->score = 0;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->velocityX = 1;
    ball->velocityY = 1;
}

void drawGame(Paddle *player, Paddle *ai, Ball *ball) {
    clear();
    drawBorder();
    mvprintw(player->y, player->x, "P");
    mvprintw(ai->y, ai->x, "A");
    mvprintw(ball->y, ball->x, "O");
    mvprintw(0, 2, "Player: %d  AI: %d", player->score, ai->score);
    refresh();
}

void updatePaddle(Paddle *paddle, int input) {
    if (input == KEY_UP && paddle->y > 1) {
        paddle->y--;
    } else if (input == KEY_DOWN && paddle->y < HEIGHT - 2) {
        paddle->y++;
    }
}

void updateBall(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->velocityX;
    ball->y += ball->velocityY;

    if (ball->y <= 1 || ball->y >= HEIGHT - 1) {
        ball->velocityY *= -1;
    }

    if (ball->x == player->x + 1 && ball->y == player->y) {
        ball->velocityX *= -1;
    } else if (ball->x == ai->x - 1 && ball->y == ai->y) {
        ball->velocityX *= -1;
    }

    if (ball->x <= 1) {
        ai->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }

    if (ball->x >= WIDTH - 1) {
        player->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void aiMovement(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y && ai->y > 1) {
        ai->y--;
    } else if (ball->y > ai->y && ai->y < HEIGHT - 2) {
        ai->y++;
    }
}

int main() {
    Paddle player, ai;
    Ball ball;
    int input;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    initialize(&player, &ai, &ball);

    while (1) {
        drawGame(&player, &ai, &ball);
        input = getch();
        
        if (input == 'q') break;

        updatePaddle(&player, input);
        aiMovement(&ball, &ai);
        updateBall(&ball, &player, &ai);
        usleep(50000);  // Slow down the game loop
    }

    endwin();
    return 0;
}