//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 20
#define HEIGHT 10
#define PLAYER '#'
#define AI 'O'
#define BALL 'X'
#define EMPTY ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void draw(Paddle player, Paddle ai, Ball ball) {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == player.x && i == player.y) 
                mvaddch(i, j, PLAYER);
            else if (j == ai.x && i == ai.y) 
                mvaddch(i, j, AI);
            else if (j == ball.x && i == ball.y) 
                mvaddch(i, j, BALL);
            else 
                mvaddch(i, j, EMPTY);
        }
    }
    refresh();
}

void move_ai(Ball ball, Paddle *ai) {
    if (ball.y < ai->y) {
        ai->y--;
    } else if (ball.y > ai->y) {
        ai->y++;
    }
}

void bounce_ball(Ball *ball, Paddle player, Paddle ai) {
    if (ball->y == 0 || ball->y == HEIGHT - 1) {
        ball->y *= -1; // invert y direction if hit the ceiling/floor
    }
    
    if ((ball->x == player.x && ball->y == player.y) || 
        (ball->x == ai.x && ball->y == ai.y)) {
        ball->x *= -1; // invert x direction if hit a paddle
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    timeout(100);

    Paddle player = {0, HEIGHT / 2};
    Paddle ai = {WIDTH - 1, HEIGHT / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    int ball_direction_x = 1, ball_direction_y = 1;

    while (1) {
        // Control player movement
        int ch = getch();
        if (ch == 'q') break;
        if (ch == KEY_UP && player.y > 0) player.y--;
        if (ch == KEY_DOWN && player.y < HEIGHT - 1) player.y++;

        // Move AI
        move_ai(ball, &ai);
        
        // Update ball position
        ball.x += ball_direction_x;
        ball.y += ball_direction_y;

        // Bounce ball
        bounce_ball(&ball, player, ai);

        // Draw the game state
        draw(player, ai, ball);
    }

    endwin();
    return 0;
}