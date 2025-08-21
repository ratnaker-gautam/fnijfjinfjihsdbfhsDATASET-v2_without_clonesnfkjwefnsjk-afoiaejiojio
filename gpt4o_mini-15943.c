//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize();
void cleanup();
void draw(Ball ball, Paddle player, Paddle ai);
void move_ball(Ball *ball, Paddle player, Paddle ai);
void move_ai(Paddle *ai, Ball ball);
void process_input(Paddle *player);
void update_game(Ball *ball, Paddle *player, Paddle *ai);

int main() {
    initialize();

    Ball ball = {WIDTH / 2, HEIGHT / 2, BALL_SPEED, BALL_SPEED};
    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};

    while (1) {
        clear();
        draw(ball, player, ai);
        process_input(&player);
        move_ball(&ball, player, ai);
        move_ai(&ai, ball);
        refresh();
        usleep(50000);
    }

    cleanup();
    return 0;
}

void initialize() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
}

void cleanup() {
    endwin();
}

void draw(Ball ball, Paddle player, Paddle ai) {
    mvprintw(ball.y, ball.x, "O");
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(player.y + i, player.x, "|");
        mvprintw(ai.y + i, ai.x, "|");
    }
    mvprintw(0, 0, "Use W to move up, S to move down. Press Q to exit.");
}

void move_ball(Ball *ball, Paddle player, Paddle ai) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y *= -1; // Bounce off top/bottom
    }
    if (ball->x <= player.x + 1 && ball->y >= player.y && ball->y < player.y + PADDLE_HEIGHT) {
        ball->dir_x *= -1; // Bounce off player paddle
    }
    if (ball->x >= ai.x - 1 && ball->y >= ai.y && ball->y < ai.y + PADDLE_HEIGHT) {
        ball->dir_x *= -1; // Bounce off AI paddle
    }
    if (ball->x < 0 || ball->x > WIDTH) {
        ball->x = WIDTH / 2; // Reset ball position
        ball->y = HEIGHT / 2;
    }
}

void move_ai(Paddle *ai, Ball ball) {
    if (ball.y < ai->y && ai->y > 0) {
        ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1 && ai->y < HEIGHT - PADDLE_HEIGHT) {
        ai->y++;
    }
}

void process_input(Paddle *player) {
    int ch = getch();
    if (ch == 'w' && player->y > 0) {
        player->y--;
    } else if (ch == 's' && player->y < HEIGHT - PADDLE_HEIGHT) {
        player->y++;
    } else if (ch == 'q') {
        cleanup();
        exit(0);
    }
}