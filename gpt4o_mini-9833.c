//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int exists;
} Brick;

Brick bricks[BRICK_ROWS][BRICK_COLS];
Paddle paddle;
Ball ball;

void init(); 
void draw(); 
void update(); 
void cleanup(); 
void setup_bricks(); 
void move_ball(); 
int check_collision(); 

int main() {
    init();
    setup_bricks();
    while (1) {
        clear();
        draw();
        update();
        move_ball();
        if (ball.y >= HEIGHT) {
            break; // Game over
        }
        refresh();
        usleep(80000); // Control frame rate
    }
    cleanup();
    return 0;
}

void init() {
    initscr(); 
    cbreak(); 
    noecho(); 
    keypad(stdscr, TRUE); 
    curs_set(FALSE); 
    srand(time(NULL));

    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2; 
    paddle.y = HEIGHT - 1; 

    ball.x = WIDTH / 2; 
    ball.y = HEIGHT / 2; 
    ball.dx = (rand() % 2 ? 1 : -1); 
    ball.dy = -1; 
}

void draw() {
    for (int i = 0; i < WIDTH + 2; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT + 1, i, "#");
    }
    for (int i = 1; i <= HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH + 1, "#");
    }

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].exists) {
                mvprintw(i + 1, j * 4 + 1, "****");
            }
        }
    }

    mvprintw(paddle.y, paddle.x, "-------");

    mvprintw(ball.y, ball.x, "O");
}

void update() {
    int ch = getch();
    if (ch == KEY_LEFT && paddle.x > 1) {
        paddle.x -= 2;
    }
    if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
        paddle.x += 2;
    }
}

void move_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 1 || ball.x >= WIDTH) {
        ball.dx *= -1; 
    }
    if (ball.y <= 0) {
        ball.dy *= -1; 
    }
  
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH) {
        ball.dy *= -1; 
    }

    if (check_collision()) {
        ball.dy *= -1; 
    }
}

int check_collision() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].exists) {
                if (ball.x >= j * 4 + 1 && ball.x <= j * 4 + 4 && ball.y == i + 1) {
                    bricks[i][j].exists = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void setup_bricks() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].exists = 1;
        }
    }
}

void cleanup() {
    endwin(); 
    printf("Game Over! Thanks for playing!\n");
}