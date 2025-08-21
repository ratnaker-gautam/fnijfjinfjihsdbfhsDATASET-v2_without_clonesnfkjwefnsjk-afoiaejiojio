//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: energetic
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 10
#define PADDLE_WIDTH 4
#define BALL_SYMBOL 'O'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize() {
    initscr(); // Start ncurses mode
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys
    noecho(); // Do not echo input
    curs_set(0); // Hide the cursor
    timeout(100); // Refresh every 100 ms
}

void draw_border() {
    for (int x = 0; x < WIDTH + 2; x++) {
        mvaddch(0, x, '#');
        mvaddch(HEIGHT + 1, x, '#');
    }
    for (int y = 0; y < HEIGHT + 2; y++) {
        mvaddch(y, 0, '#');
        mvaddch(y, WIDTH + 1, '#');
    }
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(HEIGHT, paddle.x + i, '=');
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, BALL_SYMBOL);
}

void clear_ball(Ball ball) {
    mvaddch(ball.y, ball.x, ' ');
}

int main() {
    srand(time(NULL));
    initialize();
    
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    int ball_speed_x = 1, ball_speed_y = 1;
    
    while (1) {
        clear_ball(ball);
        ball.x += ball_speed_x;
        ball.y += ball_speed_y;

        if (ball.x <= 1 || ball.x >= WIDTH) ball_speed_x = -ball_speed_x; // Bounce off walls
        if (ball.y <= 1) ball_speed_y = -ball_speed_y; // Bounce off ceiling

        // Ball hits the paddle
        if (ball.y == HEIGHT - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
            ball_speed_y = -ball_speed_y;
            ball.y = HEIGHT - 2; // Adjust ball position to be above paddle
        }

        // Ball misses paddle
        if (ball.y > HEIGHT) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "GAME OVER!");
            refresh();
            getch();
            break;
        }

        draw_border();
        draw_paddle(paddle);
        draw_ball(ball);
        refresh();

        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 1) paddle.x--;
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;
    }
    
    endwin(); // End ncurses mode
    
    return 0;
}