//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: innovative
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_LENGTH 8
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define BRICK_WIDTH 3
#define BRICK_HEIGHT 1
#define BALL_CHAR 'O'
#define PADDLE_CHAR '-'
#define BRICK_CHAR '#'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int exists;
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[BRICK_ROWS * BRICK_COLS];

void initialize() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    srand(time(NULL));

    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 3;
    ball.dx = 1;
    ball.dy = -1;

    paddle.x = (WIDTH / 2) - (PADDLE_LENGTH / 2);
    paddle.y = HEIGHT - 1;

    for(int i = 0; i < BRICK_ROWS; i++) {
        for(int j = 0; j < BRICK_COLS; j++) {
            bricks[i * BRICK_COLS + j].x = j * (BRICK_WIDTH + 1) + 1;
            bricks[i * BRICK_COLS + j].y = i + 1;
            bricks[i * BRICK_COLS + j].exists = 1; 
        }
    }
}

void draw() {
    clear();
    
    // Draw Paddle
    mvprintw(paddle.y, paddle.x, "%.*s", PADDLE_LENGTH, PADDLE_CHAR);
    
    // Draw Ball
    mvaddch(ball.y, ball.x, BALL_CHAR);
    
    // Draw Bricks
    for(int i = 0; i < BRICK_ROWS * BRICK_COLS; i++) {
        if (bricks[i].exists) {
            mvaddch(bricks[i].y, bricks[i].x, BRICK_CHAR);
        }
    }
    
    refresh();
}

void update() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Check collision with walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dx *= -1;
    }
    if (ball.y <= 0) {
        ball.dy *= -1;
    }
    if (ball.y >= HEIGHT) {
        endwin();
        printf("Game Over!\n");
        exit(0);
    }

    // Check paddle collision
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_LENGTH) {
        ball.dy *= -1;
    }

    // Check brick collision
    for(int i = 0; i < BRICK_ROWS * BRICK_COLS; i++) {
        if (bricks[i].exists && ball.y == bricks[i].y && ball.x >= bricks[i].x && ball.x < bricks[i].x + BRICK_WIDTH) {
            bricks[i].exists = 0;
            ball.dy *= -1;
            break;
        }
    }

    // Move paddle
    int ch = getch();
    if (ch == KEY_LEFT && paddle.x > 0) {
        paddle.x--;
    } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_LENGTH) {
        paddle.x++;
    }
}

int main() {
    initialize();
    
    while (1) {
        draw();
        update();
        usleep(50000);
    }

    endwin();
    return 0;
}