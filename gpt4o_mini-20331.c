//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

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

void setup() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = HEIGHT - 1;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].exists = 1;
        }
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) printf("#");
            if (i == ball.y && j == ball.x) {
                printf("O");
            } else if (i == paddle.y && j >= paddle.x && j < paddle.x + PADDLE_WIDTH) {
                printf("=");
            } else {
                int brick_found = 0;
                for (int k = 0; k < BRICK_ROWS; k++) {
                    if (bricks[k][j / 4].exists && i == k) {
                        printf("X");
                        brick_found = 1;
                        break;
                    }
                }
                if (!brick_found) {
                    printf(" ");
                }
            }
            if (j == WIDTH - 1) printf("#");
        }
        printf("\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update() {
    ball.x++;
    ball.y--;

    // Ball collision with paddle
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.y--;
    }

    // Ball collision with walls
    if (ball.x >= WIDTH) { 
        ball.x = WIDTH - 1; 
        ball.x--; // reverse direction
    }
    if (ball.x < 0) {
        ball.x = 0; 
        ball.x++; // reverse direction
    }
    if (ball.y < 0) {
        ball.y = 0; 
        ball.y++; // reverse direction
    }
    if (ball.y >= HEIGHT) {
        printf("Game Over! You lost!\n");
        exit(0);
    }

    // Ball collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].exists && ball.y == i && ball.x >= j * 4 && ball.x < (j + 1) * 4) {
                bricks[i][j].exists = 0;
                ball.y--; // reverse direction
            }
        }
    }
}

void control() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle.x > 0) {
            paddle.x--;
        } else if (c == 'd' && paddle.x + PADDLE_WIDTH < WIDTH) {
            paddle.x++;
        }
    }
}

int main() {
    setup();
    while (1) {
        draw();
        control();
        update();
        usleep(100000); // Control the speed of the game
    }
    return 0;
}