//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'

typedef struct {
    int x, y;
    int direction_x, direction_y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize();
void draw_border();
void draw_ball(Ball ball);
void draw_paddle(Paddle paddle);
void move_ball(Ball *ball, Paddle player, Paddle ai);
void ai_move(Paddle *ai, Ball ball);
int check_collision(Paddle paddle, Ball ball);

int main() {
    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    initialize();
    draw_border();

    while (1) {
        clear();
        draw_border();
        draw_ball(ball);
        draw_paddle(player);
        draw_paddle(ai);

        move_ball(&ball, player, ai);
        ai_move(&ai, ball);

        refresh();
        usleep(100000); // Sleep for 100 ms to control game speed

        // Player controls
        int input = getch();
        if (input == 'w' && player.y > 1) player.y--;
        else if (input == 's' && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
    }

    endwin();
    return 0;
}

void initialize() {
    initscr();            // Start curses mode
    cbreak();             // Disable line buffering
    noecho();             // Don't echo pressed keys
    keypad(stdscr, TRUE); // Enable special keys
    curs_set(0);          // Hide cursor
}

void draw_border() {
    for (int x = 0; x < WIDTH; x++) {
        mvaddch(0, x, '#');
        mvaddch(HEIGHT, x, '#');
    }
    for (int y = 0; y <= HEIGHT; y++) {
        mvaddch(y, 0, '#');
        mvaddch(y, WIDTH - 1, '#');
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, BALL_SYMBOL);
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle.y + i, paddle.x, PADDLE_SYMBOL);
    }
}

void move_ball(Ball *ball, Paddle player, Paddle ai) {
    ball->x += ball->direction_x;
    ball->y += ball->direction_y;

    // Check for wall collisions
    if (ball->y <= 0 || ball->y >= HEIGHT) {
        ball->direction_y *= -1; // Reverse Y direction
    }

    // Check for paddle collisions
    if (check_collision(player, *ball) || check_collision(ai, *ball)) {
        ball->direction_x *= -1; // Reverse X direction
    }
}

void ai_move(Paddle *ai, Ball ball) {
    // Simple AI: move the paddle towards the ball's Y position
    if (ball.y < ai->y) {
        if (ai->y > 1) ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT) ai->y++;
    }
}

int check_collision(Paddle paddle, Ball ball) {
    return (ball.x == paddle.x && ball.y >= paddle.y && ball.y < paddle.y + PADDLE_HEIGHT);
}