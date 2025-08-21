//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define MAX_BRICKS 50
#define BRICK_WIDTH 4
#define BRICK_HEIGHT 2

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int isActive;
} Brick;

Brick bricks[MAX_BRICKS];
Ball ball;
Paddle paddle;
int score = 0;
int lives = 3;

void init_game();
void draw();
void update();
void input();
int check_collision();
void reset_ball();
void create_bricks();

int main() {
    init_game();
    create_bricks();

    while (lives > 0) {
        clear();
        draw();
        input();
        update();

        if (check_collision()) {
            reset_ball();
            ball.y = HEIGHT - 3;
            lives--;
        }

        refresh();
        usleep(100000);
    }

    endwin();
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}

void init_game() {
    initscr();              // Start ncurses mode
    noecho();               // Don't echo pressed keys
    cbreak();               // Respond to keys immediately
    keypad(stdscr, TRUE);   // Enable arrow keys
    curs_set(0);            // Hide cursor
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 3;
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 2;
}

void create_bricks() {
    int index = 0;
    for (int y = 1; y < 6; y++) {
        for (int x = 1; x < WIDTH - 1; x += BRICK_WIDTH + 1) {
            if (index < MAX_BRICKS) {
                bricks[index].x = x;
                bricks[index].y = y;
                bricks[index].isActive = 1;
                index++;
            }
        }
    }
}

void reset_ball() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 3;
}

void draw() {
    mvprintw(0, 0, "Score: %d  Lives: %d", score, lives);
    
    // Draw Paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '#');
    }

    // Draw Ball
    mvaddch(ball.y, ball.x, 'O');

    // Draw Bricks
    for (int i = 0; i < MAX_BRICKS; i++) {
        if (bricks[i].isActive) {
            for (int j = 0; j < BRICK_HEIGHT; j++) {
                mvaddch(bricks[i].y + j, bricks[i].x, '=');
            }
        }
    }
}

void update() {
    ball.y -= 1; // Ball moves up
    if (ball.y < 1) {
        ball.y = HEIGHT - 3; // Reset ball position if it goes out of bounds
    }
}

void input() {
    int ch = getch();
    if (ch == KEY_LEFT && paddle.x > 0) {
        paddle.x -= 2;
    } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
        paddle.x += 2;
    }
}

int check_collision() {
    // Ball collision with paddle
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        score += 10;
        ball.y -= 1; // Reset ball after collision
        return 0; // No collision with bricks, ball still in play
    }

    // Ball collision with bricks
    for (int i = 0; i < MAX_BRICKS; i++) {
        if (bricks[i].isActive && ball.x >= bricks[i].x && ball.x < bricks[i].x + BRICK_WIDTH && 
            ball.y >= bricks[i].y && ball.y < bricks[i].y + BRICK_HEIGHT) {
            bricks[i].isActive = 0; // Remove brick
            score += 50; // Score for removing brick
            return 0; // Collision detected
        }
    }

    return 1; // No collision at all
}