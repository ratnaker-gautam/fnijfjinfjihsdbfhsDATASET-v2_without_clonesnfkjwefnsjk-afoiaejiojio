//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL 'O'
#define PADDLE '|'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int y;
} Paddle;

void init();
void draw(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle);
void update(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle);
void input(Paddle *playerPaddle);
void ai_move(Paddle *aiPaddle, Ball *ball);
int check_collision(Ball *ball, Paddle *paddle);

int main() {
    init();
    Paddle playerPaddle = { HEIGHT / 2 - PADDLE_HEIGHT / 2 };
    Paddle aiPaddle = { HEIGHT / 2 - PADDLE_HEIGHT / 2 };
    Ball ball = { WIDTH / 2, HEIGHT / 2 };
    int ballDirectionX = 1, ballDirectionY = 1;

    while (1) {
        clear();
        draw(&ball, &playerPaddle, &aiPaddle);
        input(&playerPaddle);
        ai_move(&aiPaddle, &ball);

        // Update ball position
        ball.x += ballDirectionX;
        ball.y += ballDirectionY;

        // Check for ball collision with paddles
        if (check_collision(&ball, &playerPaddle) || check_collision(&ball, &aiPaddle)) {
            ballDirectionX = -ballDirectionX; // Reverse direction on collision
        }

        // Check for ball out of bounds (game over condition)
        if (ball.x <= 0 || ball.x >= WIDTH) {
            mvprintw(HEIGHT / 2, (WIDTH / 2) - 6, "Game Over!");
            refresh();
            sleep(2);
            break; // Exit the game loop
        }

        // Check for ball collision with top/bottom walls
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ballDirectionY = -ballDirectionY; // Reverse vertical direction
        }

        usleep(50000); // Control the speed of the game
    }
    
    endwin(); // End ncurses mode
    return 0;
}

void init() {
    initscr(); // Start ncurses mode
    noecho(); // Don't echo input
    cbreak(); // Disable line buffering
    curs_set(0); // Hide cursor
    srand(time(NULL)); // Seed random number generator
}

void draw(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    mvaddch(ball->y, ball->x, BALL); // Draw the ball
    // Draw player paddle
    for (int i = 0; i < PADDLE_HEIGHT; ++i) {
        mvaddch(playerPaddle->y + i, 1, PADDLE);
    }
    // Draw AI paddle
    for (int i = 0; i < PADDLE_HEIGHT; ++i) {
        mvaddch(aiPaddle->y + i, WIDTH - 2, PADDLE);
    }
    refresh(); // Refresh the screen
}

void input(Paddle *playerPaddle) {
    int ch = getch();
    if (ch == 'w' && playerPaddle->y > 0) {
        playerPaddle->y--; // Move up
    } else if (ch == 's' && playerPaddle->y < HEIGHT - PADDLE_HEIGHT) {
        playerPaddle->y++; // Move down
    }
}

void ai_move(Paddle *aiPaddle, Ball *ball) {
    if (ball->y < aiPaddle->y) {
        if (aiPaddle->y > 0) {
            aiPaddle->y--; // Move AI paddle up
        }
    } else if (ball->y > aiPaddle->y + PADDLE_HEIGHT - 1) {
        if (aiPaddle->y < HEIGHT - PADDLE_HEIGHT) {
            aiPaddle->y++; // Move AI paddle down
        }
    }
}

int check_collision(Ball *ball, Paddle *paddle) {
    return ball->x <= 2 && // Check if ball is in the first column (player paddle)
           ball->y >= paddle->y && 
           ball->y < paddle->y + PADDLE_HEIGHT; // Check vertical collision
}