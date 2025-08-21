//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int x;
    int y;
    int dirX;
    int dirY;
} Ball;

void initializeGame(Paddle *paddle, Ball *ball) {
    paddle->x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle->y = HEIGHT - 1;
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dirX = 1;
    ball->dirY = 1;
}

void draw(Paddle paddle, Ball ball, int score) {
    clear();
    mvprintw(0, 0, "Score: %d", score);
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(1, i, '-');
    }
    mvaddch(ball.y, ball.x, 'O');
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }
    refresh();
}

void update(Paddle *paddle, Ball *ball, int *score) {
    if (ball->x <= 1 || ball->x >= WIDTH - 2) ball->dirX *= -1; // Bounce on left/right walls
    if (ball->y <= 1) ball->dirY *= -1; // Bounce on the ceiling

    // Check for collision with paddle
    if (ball->y == paddle->y - 1 && ball->x >= paddle->x && ball->x < paddle->x + PADDLE_WIDTH) {
        ball->dirY *= -1;
        (*score)++;
    }

    // If the ball falls below the paddle, game over
    if (ball->y >= HEIGHT) {
        mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
        mvprintw(HEIGHT / 2 + 1, WIDTH / 2 - 5, "Score: %d", *score);
        refresh();
        sleep(3);
        exit(0);
    }

    ball->x += ball->dirX;
    ball->y += ball->dirY;
}

void movePaddle(Paddle *paddle, int ch) {
    if (ch == KEY_LEFT && paddle->x > 1) paddle->x--;
    if (ch == KEY_RIGHT && paddle->x < WIDTH - PADDLE_WIDTH - 1) paddle->x++;
}

int main() {
    Paddle paddle;
    Ball ball;
    int score = 0;
    int ch;

    initscr(); 
    noecho(); 
    cbreak(); 
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0); 

    initializeGame(&paddle, &ball);

    while (1) {
        draw(paddle, ball, score);
        update(&paddle, &ball, &score);
        ch = getch();
        movePaddle(&paddle, ch);
        usleep(50000); // Control game speed
    }
    
    endwin();
    return 0;
}