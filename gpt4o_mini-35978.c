//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <ncurses.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_WIDTH 7

int ball_x, ball_y, ball_dx, ball_dy;
int paddle_x, paddle_y;

void init();
void draw();
void update();
void input();
int collision();

int main() {
    srand(time(NULL));
    init();
    
    while (1) {
        draw();
        input();
        update();
        if (collision()) break;
        usleep(50000);
    }
    
    endwin();
    return 0;
}

void init() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = 1;
    ball_dy = -1;
    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle_y = HEIGHT - 1;
}

void draw() {
    clear();
    mvprintw(ball_y, ball_x, "O"); // Draw the ball
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvprintw(paddle_y, paddle_x + i, "="); // Draw the paddle
    }
    refresh();
}

void update() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    }
    if (ball_y == paddle_y - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    } else if (ball_y >= HEIGHT) {
        ball_dy = 0; // Ball falls below the screen
    }
}

void input() {
    int ch = getch();
    if (ch == KEY_LEFT && paddle_x > 0) {
        paddle_x--;
    }
    else if (ch == KEY_RIGHT && paddle_x < WIDTH - PADDLE_WIDTH) {
        paddle_x++;
    }
}

int collision() {
    return ball_y >= HEIGHT;
}