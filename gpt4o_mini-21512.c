//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '#'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize();
void draw(Ball ball, Paddle player, Paddle ai);
void update_ball(Ball *ball, Paddle player, Paddle ai);
void update_ai(Paddle *ai, Ball ball);
void move_paddle(Paddle *paddle, int dir);
int check_collision(Ball ball, Paddle paddle);

int main() {
    initialize();
    
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    
    while (1) {
        int ch = getch();

        if (ch == 'q') break;  // Quit game on 'q'
        if (ch == KEY_UP) move_paddle(&player, -1);
        else if (ch == KEY_DOWN) move_paddle(&player, 1);

        update_ai(&ai, ball);
        update_ball(&ball, player, ai);
        draw(ball, player, ai);
    }

    endwin();
    return 0;
}

void initialize() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100);
}

void draw(Ball ball, Paddle player, Paddle ai) {
    clear();
    mvaddch(ball.y, ball.x, BALL_SYMBOL);
    
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player.y + i, player.x, PADDLE_SYMBOL);
        mvaddch(ai.y + i, ai.x, PADDLE_SYMBOL);
    }

    refresh();
}

void update_ball(Ball *ball, Paddle player, Paddle ai) {
    static int dir_x = 1, dir_y = 1;

    // Update ball position
    ball->x += dir_x;
    ball->y += dir_y;

    // Check for wall collision
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        dir_y = -dir_y;
    }

    // Check for paddle collision
    if (check_collision(*ball, player) || check_collision(*ball, ai)) {
        dir_x = -dir_x;
    }

    // Reset ball position if it goes out of bounds
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        dir_x = -dir_x;  // Reset direction
    }
}

int check_collision(Ball ball, Paddle paddle) {
    return ball.x == paddle.x && ball.y >= paddle.y && ball.y < paddle.y + PADDLE_HEIGHT;
}

void update_ai(Paddle *ai, Ball ball) {
    // Simple AI: move toward the ball's y position
    if (ball.y < ai->y) {
        move_paddle(ai, -1);
    } else if (ball.y >= ai->y + PADDLE_HEIGHT) {
        move_paddle(ai, 1);
    }
}

void move_paddle(Paddle *paddle, int dir) {
    if (dir < 0 && paddle->y > 0) {
        paddle->y += dir;  // Move up
    }
    if (dir > 0 && paddle->y < HEIGHT - PADDLE_HEIGHT) {
        paddle->y += dir;  // Move down
    }
}