//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <math.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 1
#define NUM_BRICKS (WIDTH / BRICK_WIDTH)
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
} Brick;

void setupBricks(Brick bricks[NUM_BRICKS]) {
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = i * BRICK_WIDTH;
        bricks[i].y = 2;  // Last row of bricks
    }
}

void drawBorder() {
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
}

void drawBricks(Brick bricks[NUM_BRICKS]) {
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].y > 0) { // If the brick is still alive
            printf("\033[%d;%dH#####", bricks[i].y, bricks[i].x + 1);
        }
    }
}

void drawPaddle(Paddle paddle) {
    printf("\033[%d;%dH=====", paddle.y, paddle.x + 1);
}

void drawBall(Ball ball) {
    printf("\033[%d;%dH o ", ball.y, ball.x + 1);
}

void clearScreen() {
    printf("\033[H\033[J");
}

struct termios original_termios;

void disableRawMode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
}
void enableRawMode() {
    tcgetattr(STDIN_FILENO, &original_termios);
    atexit(disableRawMode);
    struct termios raw = original_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int main() {
    enableRawMode();

    Ball ball = {WIDTH / 2, HEIGHT - 3};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    Brick bricks[NUM_BRICKS];
    setupBricks(bricks);

    int ball_dx = 1;
    int ball_dy = -1;

    while (1) {
        clearScreen();
        drawBorder();
        drawBricks(bricks);
        drawPaddle(paddle);
        drawBall(ball);
        printf("\033[%d;%dH", HEIGHT + 1, 0); // Move cursor out of screen

        // Update ball position
        ball.x += ball_dx;
        ball.y += ball_dy;

        // Check ball collisions with walls
        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            ball_dx = -ball_dx; // Reverse direction
        }
        if (ball.y <= 0) {
            ball_dy = -ball_dy; // Reverse direction
        }

        // Check if mouse is on paddle
        if (ball.y == paddle.y - 1 &&
            ball.x >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH) {
            ball_dy = -ball_dy; // Bounce off paddle
        }

        // Check brick collisions
        for (int i = 0; i < NUM_BRICKS; i++) {
            if (bricks[i].y > 0 && ball.y == bricks[i].y - 1 &&
                ball.x >= bricks[i].x && ball.x < bricks[i].x + BRICK_WIDTH) {
                ball_dy = -ball_dy; // Bounce
                bricks[i].y = 0; // Remove brick
            }
        }

        // Check game over state
        if (ball.y > HEIGHT) {
            printf("\033[%d;%dHGame Over!", HEIGHT / 2, WIDTH / 2 - 5);
            break;
        }

        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && paddle.x > 0) {
                paddle.x--; // Move left
            }
            if (c == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) {
                paddle.x++; // Move right
            }
            if (c == 'q') {
                break; // Quit game
            }
        }

        usleep(100000); // Control game speed
    }

    printf("\033[0m\n"); // Reset colors
    return 0;
}