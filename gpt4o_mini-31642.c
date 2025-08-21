//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL '*'
#define PADDLE '|'
#define AI_PADDLE '|'

typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

typedef struct {
    int y;
} Paddle;

void initialize_game(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dir_x = (rand() % 2 == 0) ? 1 : -1;
    ball->dir_y = (rand() % 2 == 0) ? 1 : -1;

    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw_ball(Ball *ball) {
    mvprintw(ball->y, ball->x, "%c", BALL);
}

void draw_paddle(Paddle *paddle, int x) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle->y + i, x, "%c", PADDLE);
    }
}

void erase_ball(Ball *ball) {
    mvprintw(ball->y, ball->x, " ");
}

void erase_paddle(Paddle *paddle, int x) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle->y + i, x, " ");
    }
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    erase_ball(ball);

    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y = -ball->dir_y;
    }

    if (ball->x == 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        ball->dir_x = -ball->dir_x;
    }
    else if (ball->x == WIDTH - 2 && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        ball->dir_x = -ball->dir_x;
    }

    if (ball->x < 0 || ball->x >= WIDTH) {
        // Reset ball to center if out of bounds
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dir_x *= (rand() % 2 == 0) ? 1 : -1;
        ball->dir_y *= (rand() % 2 == 0) ? 1 : -1;
    }

    draw_ball(ball);
}

void update_ai(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y--;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }
}

void move_player(Paddle *player, int direction) {
    erase_paddle(player, 1);
    player->y += direction;
    if (player->y < 0) player->y = 0;
    if (player->y > HEIGHT - PADDLE_HEIGHT) player->y = HEIGHT - PADDLE_HEIGHT;
    draw_paddle(player, 1);
}

int main() {
    srand(time(0));
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100);

    Ball ball;
    Paddle player, ai;
    initialize_game(&ball, &player, &ai);

    while (1) {
        erase_paddle(&player, 1);
        draw_paddle(&player, 1);
        erase_paddle(&ai, WIDTH - 2);
        draw_paddle(&ai, WIDTH - 2);
        update_ball(&ball, &player, &ai);
        update_ai(&ball, &ai);

        int ch = getch();
        if (ch == 'q') break;
        if (ch == KEY_UP) move_player(&player, -1);
        if (ch == KEY_DOWN) move_player(&player, 1);
        
        refresh();
        usleep(10000);
    }

    endwin();
    return 0;
}