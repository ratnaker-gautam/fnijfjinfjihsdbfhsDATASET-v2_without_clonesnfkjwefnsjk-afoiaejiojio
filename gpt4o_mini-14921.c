//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 8
#define NUM_BRICKS 24
#define BRICK_ROWS 3

typedef struct {
    int x;
    int y;
    int alive;
} Brick;

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int x;
    int y;
    int vx;
    int vy;
} Ball;

Brick bricks[NUM_BRICKS];
Paddle paddle;
Ball ball;
int score = 0;
int lives = 3;
int gameover = 0;

void setup() {
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = (i % 8) * 5 + 1;
        bricks[i].y = (i / 8) + 1;
        bricks[i].alive = 1;
    }
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 1;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;
    ball.vx = 1;
    ball.vy = -1;
}

void draw() {
    system("clear"); // Clear the screen

    // Draw bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].alive) {
            printf("\033[31m"); // Red color
            printf("\033[%d;%dH####", bricks[i].y, bricks[i].x);
            printf("\033[0m"); // Reset color
        }
    }

    // Draw paddle
    printf("\033[34m"); // Blue color
    printf("\033[%d;%dH========", paddle.y, paddle.x);
    printf("\033[0m"); // Reset color

    // Draw ball
    printf("\033[32m"); // Green color
    printf("\033[%d;%dHO", ball.y, ball.x);
    printf("\033[0m"); // Reset color

    // Draw score and lives
    printf("\033[0;0HScore: %d Lives: %d\n", score, lives);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int hasinput = 0;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    if (read(STDIN_FILENO, &ch, 1) == 1) {
        hasinput = ch;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return hasinput;
}

void handle_input() {
    int input = kbhit();
    if (input) {
        if (input == 27) { // Escape sequence
            getchar(); // Skip the next character (the [
            switch (getchar()) {
                case 'D': // Left arrow
                    if (paddle.x > 0) {
                        paddle.x -= 2; // Move paddle left
                    }
                    break;
                case 'C': // Right arrow
                    if (paddle.x < WIDTH - PADDLE_WIDTH) {
                        paddle.x += 2; // Move paddle right
                    }
                    break;
            }
        }
    }
}

void update() {
    ball.x += ball.vx;
    ball.y += ball.vy;

    // Ball hits left or right wall
    if (ball.x <= 0 || ball.x >= WIDTH) {
        ball.vx = -ball.vx;
    }

    // Ball hits top
    if (ball.y <= 0) {
        ball.vy = -ball.vy;
    }

    // Ball hits bottom
    if (ball.y >= HEIGHT) {
        lives--;
        ball.x = WIDTH / 2; // Reset ball position
        ball.y = HEIGHT - 2;
        if (lives <= 0) {
            gameover = 1;
        }
    }

    // Ball hits paddle
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH) {
        ball.vy = -ball.vy;
    }

    // Ball hits bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].alive && ball.x >= bricks[i].x && ball.x < bricks[i].x + 4 && ball.y == bricks[i].y) {
            bricks[i].alive = 0;
            ball.vy = -ball.vy;
            score += 10;
        }
    }
}

void cleanup() {
    printf("\033[2J"); // Clear screen
    printf("\033[0;0HGame Over! Your score: %d\n", score);
    exit(0);
}

int main() {
    setup();
    while (!gameover) {
        draw();
        handle_input();
        update();
        usleep(50000); // Sleep for a short duration
    }
    cleanup();
    return 0;
}