//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h> // for usleep

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL_SPEED 1

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize_game(Paddle *player, Paddle *ai, Ball *ball);
void draw_game(Paddle player, Paddle ai, Ball ball);
void update_ball(Ball *ball, Paddle player, Paddle ai);
void ai_move(Paddle *ai, Ball ball);
int check_collision(Ball ball, Paddle paddle);
void move_paddle(Paddle *paddle, int direction);

int main() {
    Paddle player, ai;
    Ball ball;

    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100); // Non-blocking input

    initialize_game(&player, &ai, &ball);

    while (1) {
        clear();
        draw_game(player, ai, ball);
        refresh();
        
        // Player control
        int ch = getch();
        if (ch == 'q') break; // Quit
        if (ch == KEY_UP) move_paddle(&player, -1);
        if (ch == KEY_DOWN) move_paddle(&player, 1);
        
        ai_move(&ai, ball);
        update_ball(&ball, player, ai);
        
        usleep(10000); // Game speed control
    }

    endwin();
    return 0;
}

void initialize_game(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    
    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = BALL_SPEED;
    ball->dy = BALL_SPEED;
}

void draw_game(Paddle player, Paddle ai, Ball ball) {
    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(player.y + i, player.x, "|");
        mvprintw(ai.y + i, ai.x, "|");
    }

    // Draw ball
    mvprintw(ball.y, ball.x, "O");
}

void update_ball(Ball *ball, Paddle player, Paddle ai) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Check for collisions with top/bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dy = -ball->dy;
    }

    // Check for collisions with paddles
    if (check_collision(*ball, player) || check_collision(*ball, ai)) {
        ball->dx = -ball->dx;
    }

    // Reset ball if it goes out of bounds
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dx = BALL_SPEED * ((ball->dx > 0) ? -1 : 1);
    }
}

void ai_move(Paddle *ai, Ball ball) {
    if (ball.y < ai->y) {
        move_paddle(ai, -1);
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        move_paddle(ai, 1);
    }
}

int check_collision(Ball ball, Paddle paddle) {
    if (ball.x == paddle.x &&
        ball.y >= paddle.y &&
        ball.y < paddle.y + PADDLE_HEIGHT) {
        return 1;
    }
    return 0;
}

void move_paddle(Paddle *paddle, int direction) {
    paddle->y += direction;
    if (paddle->y < 0) paddle->y = 0;
    if (paddle->y > HEIGHT - PADDLE_HEIGHT) paddle->y = HEIGHT - PADDLE_HEIGHT;
}