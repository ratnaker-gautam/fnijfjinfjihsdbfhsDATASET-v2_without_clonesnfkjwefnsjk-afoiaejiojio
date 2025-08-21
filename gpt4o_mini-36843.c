//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 15
#define PADDLE_WIDTH 3
#define NUM_BRICKS 30

typedef struct {
    int x, y;
    int width;
    int height;
} Paddle;

typedef struct {
    int x, y;
    int width;
    int height;
    int isActive;
} Brick;

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

void initPaddle(Paddle *paddle) {
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle->y = HEIGHT - 1;
    paddle->width = PADDLE_WIDTH;
    paddle->height = 1;
}

void initBall(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = 1;
    ball->dy = -1;
}

void initBricks(Brick bricks[]) {
    int row, col, index = 0;
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 10; col++) {
            bricks[index].x = col * 2;
            bricks[index].y = row;
            bricks[index].width = 2;
            bricks[index].height = 1;
            bricks[index].isActive = 1;
            index++;
        }
    }
}

void draw(Paddle paddle, Ball ball, Brick bricks[]) {
    system("clear");
    
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    
    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            int isBrick = 0;
            for (int i = 0; i < NUM_BRICKS; i++) {
                if (bricks[i].isActive && bricks[i].x == x && bricks[i].y == y) {
                    printf("=");
                    isBrick = 1;
                    break;
                }
            }
            if (!isBrick) {
                if (x == ball.x && y == ball.y) {
                    printf("O");
                } else if (y == paddle.y && x >= paddle.x && x < paddle.x + paddle.width) {
                    printf("=");
                } else {
                    printf(" ");
                }
            }
        }
        printf("#\n");
    }
    
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
}

void input(Paddle *paddle) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && paddle->x > 0) {
            paddle->x--;
        } else if (ch == 'd' && paddle->x + paddle->width < WIDTH) {
            paddle->x++;
        }
    }
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void updateBall(Ball *ball, Paddle paddle, Brick bricks[]) {
    ball->x += ball->dx;
    ball->y += ball->dy;
    
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->dx *= -1;
    }
    if (ball->y <= 0) {
        ball->dy *= -1;
    }
    if (ball->y >= HEIGHT - 1) {
        printf("Game Over! You lost.\n");
        exit(0);
    }
    
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].isActive && ball->x >= bricks[i].x && ball->x < bricks[i].x + bricks[i].width && ball->y == bricks[i].y) {
            bricks[i].isActive = 0;
            ball->dy *= -1;
        }
    }
    
    if (ball->y == paddle.y && ball->x >= paddle.x && ball->x < paddle.x + paddle.width) {
        ball->dy *= -1;
    }
}

int main() {
    Paddle paddle;
    Ball ball;
    Brick bricks[NUM_BRICKS];
    
    initPaddle(&paddle);
    initBall(&ball);
    initBricks(bricks);
    
    while (1) {
        draw(paddle, ball, bricks);
        input(&paddle);
        updateBall(&ball, paddle, bricks);
        usleep(100000);
    }

    return 0;
}