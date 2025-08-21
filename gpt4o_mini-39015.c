//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char screen[HEIGHT][WIDTH];

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int alive;
} Brick;

void init_screen();
void draw();
void clear_screen();
void create_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]);
void move_ball(Ball* ball, Paddle paddle, Brick bricks[BRICK_ROWS][BRICK_COLS]);
void check_collision(Ball* ball, Paddle paddle, Brick bricks[BRICK_ROWS][BRICK_COLS]);
void update_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]);
int is_game_won(Brick bricks[BRICK_ROWS][BRICK_COLS]);

int main() {
    initscr();          // Start ncurses mode
    noecho();          // Don't echo pressed keys
    cbreak();          // Disable line buffering
    timeout(100);      // Refresh every 100 milliseconds
    keypad(stdscr, TRUE);

    Ball ball = {WIDTH / 2, HEIGHT - 2, 1, -1};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    
    Brick bricks[BRICK_ROWS][BRICK_COLS];
    create_bricks(bricks);
    
    while (1) {
        clear_screen();
        move_ball(&ball, paddle, bricks);
        check_collision(&ball, paddle, bricks);
        update_bricks(bricks);
        draw();
        if (is_game_won(bricks)) {
            mvprintw(HEIGHT / 2, (WIDTH - 17) / 2, "YOU WIN!");
            refresh();
            break;
        }
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) paddle.x--;
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;
    }

    endwin();  // End ncurses mode
    return 0;
}

void init_screen() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            screen[i][j] = ' ';
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, screen[i][j]);
        }
    }
    refresh();
}

void clear_screen() {
    init_screen();
}

void create_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].x = j * 4 + 1;
            bricks[i][j].y = i + 1;
            bricks[i][j].alive = 1;
        }
}

void move_ball(Ball* ball, Paddle paddle, Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x <= 0 || ball->x >= WIDTH - 1) ball->dx *= -1;
    if (ball->y <= 0) ball->dy *= -1;
    if (ball->y >= HEIGHT) exit(0); // Game Over
}

void check_collision(Ball* ball, Paddle paddle, Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    if (ball->y == paddle.y - 1 && ball->x >= paddle.x && ball->x <= paddle.x + PADDLE_WIDTH) {
        ball->dy *= -1;
    }
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].alive && ball->x >= bricks[i][j].x && ball->x < bricks[i][j].x + 3 &&
                ball->y == bricks[i][j].y) {
                bricks[i][j].alive = 0;
                ball->dy *= -1;
            }
        }
    }
}

void update_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            if (bricks[i][j].alive)
                mvaddch(bricks[i][j].y, bricks[i][j].x, '#');
}

int is_game_won(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            if (bricks[i][j].alive) return 0;
    return 1;
}