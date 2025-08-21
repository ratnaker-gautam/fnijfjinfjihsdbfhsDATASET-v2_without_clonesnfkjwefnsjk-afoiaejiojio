//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: shocked
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <ncurses.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define WIN_WIDTH 80
#define WIN_HEIGHT 24

typedef struct {
    int y, x;
    int velocityY, velocityX;
} Ball;

typedef struct {
    int y, x;
} Paddle;

void initialize() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);
    refresh();
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle.y + i, paddle.x, PADDLE_SYMBOL);
    }
}

void clear_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle.y + i, paddle.x, ' ');
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, BALL_SYMBOL);
}

void clear_ball(Ball ball) {
    mvaddch(ball.y, ball.x, ' ');
}

void update_ball(Ball *ball) {
    ball->y += ball->velocityY;
    ball->x += ball->velocityX;

    // Bounce off top and bottom walls
    if (ball->y <= 0 || ball->y >= WIN_HEIGHT - 1) {
        ball->velocityY *= -1;
    }
}

void update_ai(Paddle *ai, Ball ball) {
    if (ball.y < ai->y) {
        ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }

    // Keep AI paddle within the window
    if (ai->y < 0) ai->y = 0;
    if (ai->y > WIN_HEIGHT - PADDLE_HEIGHT) ai->y = WIN_HEIGHT - PADDLE_HEIGHT;
}

int check_collision(Ball *ball, Paddle player, Paddle ai) {
    // Check player paddle collision
    if (ball->x == player.x && ball->y >= player.y && ball->y < player.y + PADDLE_HEIGHT) {
        ball->velocityX = 1; // Ball goes right
        return 1;
    }
    // Check AI paddle collision
    if (ball->x == ai.x && ball->y >= ai.y && ball->y < ai.y + PADDLE_HEIGHT) {
        ball->velocityX = -1; // Ball goes left
        return 1;
    }
    return 0;
}

int main() {
    initialize();

    Paddle player = {WIN_HEIGHT / 2, 1}; // Player on the left
    Paddle ai = {WIN_HEIGHT / 2, WIN_WIDTH - 2}; // AI on the right
    Ball ball = {WIN_HEIGHT / 2, WIN_WIDTH / 2, 0, 1}; // Moving right

    while (1) {
        clear();
        draw_paddle(player);
        draw_paddle(ai);
        draw_ball(ball);
        refresh();

        // User input
        int ch = getch();
        if (ch == 'q') break; // Quit the game
        if (ch == KEY_UP) {
            clear_paddle(player);
            player.y--;
            if (player.y < 0) player.y = 0;
        }
        if (ch == KEY_DOWN) {
            clear_paddle(player);
            player.y++;
            if (player.y > WIN_HEIGHT - PADDLE_HEIGHT) player.y = WIN_HEIGHT - PADDLE_HEIGHT;
        }

        clear_ball(ball);
        update_ball(&ball);
        update_ai(&ai, ball);
        check_collision(&ball, player, ai);

        // Reset ball if it goes out of bounds
        if (ball.x < 0 || ball.x >= WIN_WIDTH) {
            ball.y = WIN_HEIGHT / 2;
            ball.x = WIN_WIDTH / 2;
            ball.velocityY = 0;
            ball.velocityX = (ball.x < 0) ? 1 : -1; // Reset direction
        }

        usleep(50000); // Control the speed of the game
    }

    endwin();
    return 0;
}