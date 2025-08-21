//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 3
#define BRICK_COLS 10

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int exists;
} Brick;

Brick bricks[BRICK_ROWS][BRICK_COLS];
Ball ball;
Paddle paddle;
int score = 0;
int game_over = 0;

void initialize_game() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].exists = 1; // All bricks exist at start
        }
    }
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 1;

    score = 0;
}

void draw() {
    clear();
    mvprintw(0, 0, "Score: %d", score);
    
    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }
    
    // Draw bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].exists) {
                mvaddch(i + 1, j * 4 + 2, '#');
            }
        }
    }

    // Draw ball
    mvaddch(ball.y, ball.x, 'O');
    refresh();
}

void update_ball() {
    int dx = 1, dy = -1;

    while (!game_over) {
        ball.x += dx;
        ball.y += dy;

        // Collisions with walls
        if (ball.x <= 1 || ball.x >= WIDTH - 1) {
            dx = -dx;
        }
        if (ball.y <= 1) {
            dy = -dy;
        } 
        
        // Collision with paddle
        if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
            dy = -dy;
        } 

        // Collision with bricks
        for (int i = 0; i < BRICK_ROWS; i++) {
            for (int j = 0; j < BRICK_COLS; j++) {
                if (bricks[i][j].exists) {
                    if (ball.x >= j * 4 + 2 && ball.x < j * 4 + 2 + 2 && ball.y == i + 1) {
                        bricks[i][j].exists = 0; // break the brick
                        dy = -dy;
                        score += 10; // Increase score
                    }
                }
            }
        }

        // Game over condition
        if (ball.y >= HEIGHT) {
            game_over = 1;
        }

        draw();
        napms(50); // Frame delay
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(100);

    initialize_game();

    while (!game_over) {
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 1) {
            paddle.x--;
        } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH - 1) {
            paddle.x++;
        }

        update_ball();
    }

    endwin();
    printf("Game Over! Your score was: %d\n", score);
    return 0;
}