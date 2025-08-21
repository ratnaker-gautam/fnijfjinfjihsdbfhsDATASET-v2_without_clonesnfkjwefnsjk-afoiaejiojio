//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    int x, y;  // Ball position
    int dx, dy; // Ball direction
} Ball;

typedef struct {
    int x, y; // Paddle position
} Paddle;

typedef struct {
    int x, y;  // Brick position
    int active; // Is brick active?
} Brick;

void init();
void draw(Ball ball, Paddle paddle, Brick bricks[], int num_bricks);
void update_ball(Ball *ball, Paddle paddle, Brick bricks[], int num_bricks);
void update_paddle(Paddle *paddle);
void create_bricks(Brick bricks[]);

int main() {
    init();
    
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    Brick bricks[BRICK_ROWS * BRICK_COLS];
    create_bricks(bricks);
    
    int num_bricks = BRICK_ROWS * BRICK_COLS;

    while (1) {
        clear();
        draw(ball, paddle, bricks, num_bricks);
        update_ball(&ball, paddle, bricks, num_bricks);
        update_paddle(&paddle);
        
        refresh();
        usleep(50000);
    }

    endwin();
    return 0;
}

void init() {
    initscr();              
    noecho();               
    curs_set(FALSE);        
    cbreak();              
    nodelay(stdscr, TRUE);  
    keypad(stdscr, TRUE);   
    srand(time(NULL));      
}

void draw(Ball ball, Paddle paddle, Brick bricks[], int num_bricks) {
    mvprintw(ball.y, ball.x, "O"); // Draw ball
    mvprintw(paddle.y, paddle.x, "======"); // Draw paddle
    
    for (int i = 0; i < num_bricks; i++) {
        if (bricks[i].active) {
            mvprintw(bricks[i].y, bricks[i].x, "[]"); // Draw brick
        }
    }
}

void update_ball(Ball *ball, Paddle paddle, Brick bricks[], int num_bricks) {
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->dx *= -1; // Bounce off left/right walls
    }
    if (ball->y <= 0) {
        ball->dy *= -1; // Bounce off top wall
    }
    if (ball->y >= HEIGHT) {
        // Game over condition
        mvprintw(HEIGHT / 2, (WIDTH / 2) - 5, "GAME OVER!");
        refresh();
        usleep(2000000);
        endwin();
        exit(0);
    }
    if (ball->y == paddle.y - 1 && ball->x >= paddle.x && ball->x <= paddle.x + PADDLE_WIDTH) {
        ball->dy *= -1; // Bounce off paddle
    }
    
    // Check for collision with bricks
    for (int i = 0; i < num_bricks; i++) {
        if (bricks[i].active && ball->x >= bricks[i].x && ball->x < bricks[i].x + 2 && 
            ball->y == bricks[i].y) {
            bricks[i].active = 0; // Break the brick
            ball->dy *= -1; // Bounce
            break; 
        }
    }

    ball->x += ball->dx;
    ball->y += ball->dy;
}

void update_paddle(Paddle *paddle) {
    int ch = getch();
    if (ch == KEY_LEFT && paddle->x > 0) {
        paddle->x--; // Move left
    }
    if (ch == KEY_RIGHT && paddle->x < WIDTH - PADDLE_WIDTH) {
        paddle->x++; // Move right
    }
}

void create_bricks(Brick bricks[]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            bricks[row * BRICK_COLS + col].x = col * 5;
            bricks[row * BRICK_COLS + col].y = row + 1;
            bricks[row * BRICK_COLS + col].active = 1; // All bricks are initially active
        }
    }
}