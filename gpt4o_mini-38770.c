//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: future-proof
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 1
#define PADDLE_WIDTH 5
#define BRICK_WIDTH 6
#define BRICK_HEIGHT 2

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int x;
    int y;
    int alive;
} Brick;

// Function declarations
void init();
void draw(Ball ball, Paddle paddle, Brick bricks[], int brick_count);
void update_ball(Ball* ball, Paddle* paddle);
void check_collision(Ball* ball, Paddle* paddle, Brick bricks[], int brick_count);
int check_brick_collision(Ball* ball, Brick bricks[], int brick_count);

int main() {
    int brick_count = 8;
    Brick bricks[brick_count];
    
    // Initialize ncurses
    init();
    
    // Initialize paddle
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 2};
    
    // Initialize ball
    Ball ball = {WIDTH / 2, HEIGHT - 3};
    
    // Initialize bricks
    for (int i = 0; i < brick_count; i++) {
        bricks[i].x = (i % 8) * BRICK_WIDTH;
        bricks[i].y = i / 8;
        bricks[i].alive = 1;
    }
    
    // Game loop
    while (1) {
        clear();
        draw(ball, paddle, bricks, brick_count);
        update_ball(&ball, &paddle);
        check_collision(&ball, &paddle, bricks, brick_count);
        if (check_brick_collision(&ball, bricks, brick_count)) {
            ball.y -= 1;  // Move the ball up after collision
        }
        refresh();
        usleep(80000); // Control the frame rate
    }
    
    endwin();
    return 0;
}

void init() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(0);
    srand(time(NULL));
}

void draw(Ball ball, Paddle paddle, Brick bricks[], int brick_count) {
    mvprintw(ball.y, ball.x, "O");
    mvprintw(paddle.y, paddle.x, "-----");
    
    for (int i = 0; i < brick_count; i++) {
        if (bricks[i].alive) {
            mvprintw(bricks[i].y, bricks[i].x, "=====");
        }
    }
}

void update_ball(Ball* ball, Paddle* paddle) {
    // Simulate simple ball movement
    static int dx = 1, dy = -1;
    ball->x += dx;
    ball->y += dy;

    // Bounce off walls
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        dx = -dx;
    }
    if (ball->y <= 0) {
        dy = -dy;
    }
    if (ball->y >= HEIGHT) {
        // Reset if ball goes out of bounds (lost life)
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        dx = 1;
        dy = -1;
    }

    // Paddle movement
    int input = getch();
    switch (input) {
        case KEY_LEFT:
            if (paddle->x > 0) paddle->x--;
            break;
        case KEY_RIGHT:
            if (paddle->x < WIDTH - PADDLE_WIDTH) paddle->x++;
            break;
    }
}

void check_collision(Ball* ball, Paddle* paddle, Brick bricks[], int brick_count) {
    if (ball->y >= paddle->y - 1 && ball->y <= paddle->y &&
        ball->x >= paddle->x && ball->x <= paddle->x + PADDLE_WIDTH) {
        ball->y -= 1; // Bounce the ball up
    }
}

int check_brick_collision(Ball* ball, Brick bricks[], int brick_count) {
    for (int i = 0; i < brick_count; i++) {
        if (bricks[i].alive) {
            if (ball->y == bricks[i].y && 
                ball->x >= bricks[i].x && ball->x < bricks[i].x + BRICK_WIDTH) {
                bricks[i].alive = 0; // Destroy brick
                return 1; // Collision occurred
            }
        }
    }
    return 0; // No collision
}