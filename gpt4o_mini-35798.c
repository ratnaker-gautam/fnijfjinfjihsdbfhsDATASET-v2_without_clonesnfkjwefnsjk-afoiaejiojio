//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 30
#define HEIGHT 10
#define PADDLE_HEIGHT 3
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize();
void draw(Ball ball, Paddle player, Paddle ai);
void input(Paddle *player);
void logic(Ball *ball, Paddle player, Paddle ai);
void ai_move(Paddle *ai, Ball ball);

int main() {
    initialize();
    
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, (HEIGHT / 2) - (PADDLE_HEIGHT / 2)};
    Paddle ai = {WIDTH - 2, (HEIGHT / 2) - (PADDLE_HEIGHT / 2)};
    
    int ball_dx = 1;
    int ball_dy = 1;

    while (1) {
        clear();
        draw(ball, player, ai);
        input(&player);
        
        ball.x += ball_dx;
        ball.y += ball_dy;
        
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) ball_dy *= -1;
        logic(&ball, player, ai);
        ai_move(&ai, ball);
        
        refresh();
        usleep(100000);
    }
    endwin();
    return 0;
}

void initialize() {
    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    curs_set(0);
    keypad(stdscr, TRUE);
    box(stdscr, 0, 0);
}

void draw(Ball ball, Paddle player, Paddle ai) {
    mvaddch(ball.y, ball.x, BALL_SYMBOL);
    
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player.y + i, player.x, PADDLE_SYMBOL);
        mvaddch(ai.y + i, ai.x, PADDLE_SYMBOL);
    }
    
    mvprintw(0, 1, "Paddle Controls : W (Up), S (Down)  |  AI Opponent");
}

void input(Paddle *player) {
    int ch = getch();
    if (ch == 'w' && player->y > 0) player->y--;
    else if (ch == 's' && player->y < HEIGHT - PADDLE_HEIGHT) player->y++;
}

void logic(Ball *ball, Paddle player, Paddle ai) {
    if (ball->x == player.x + 1 && ball->y >= player.y && ball->y < player.y + PADDLE_HEIGHT) {
        ball->x++;
    } else if (ball->x == ai.x - 1 && ball->y >= ai.y && ball->y < ai.y + PADDLE_HEIGHT) {
        ball->x--;
    } else if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void ai_move(Paddle *ai, Ball ball) {
    if (ball.y < ai->y && ai->y > 0) ai->y--;
    else if (ball.y > ai->y + PADDLE_HEIGHT - 1 && ai->y < HEIGHT - PADDLE_HEIGHT) ai->y++;
}