//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <math.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLUMNS 10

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

void drawBorders();
void drawPaddle(Paddle paddle);
void drawBall(Ball ball);
void drawBricks(Brick bricks[]);
void moveBall(Ball *ball, Paddle paddle, Brick bricks[], int *score);
int checkCollision(Ball *ball, Paddle paddle);
int checkBrickCollision(Ball *ball, Brick bricks[]);
void clearScreen();
int kbhit();
char getch();
void resetGame(Ball *ball, Paddle *paddle, Brick bricks[], int *score);

int main() {
    Ball ball;
    Paddle paddle;
    Brick bricks[BRICK_ROWS * BRICK_COLUMNS];
    int score = 0, i;

    resetGame(&ball, &paddle, bricks, &score);

    while (1) {
        clearScreen();
        drawBorders();
        drawBricks(bricks);
        drawPaddle(paddle);
        drawBall(ball);
        
        moveBall(&ball, paddle, bricks, &score);
        
        if (ball.y >= HEIGHT) {
            printf("Game Over! Your score: %d\n", score);
            break;
        }

        if (kbhit()) {
            char ch = getch();
            if (ch == 'a' && paddle.x > 1) {
                paddle.x -= 2; // Move left
            } else if (ch == 'd' && paddle.x < WIDTH - PADDLE_WIDTH - 1) {
                paddle.x += 2; // Move right
            } else if (ch == 'r') {
                resetGame(&ball, &paddle, bricks, &score);
            }
        }

        usleep(100000);
    }
    return 0;
}

void drawBorders() {
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
}

void drawPaddle(Paddle paddle) {
    printf("\033[%d;%dH", HEIGHT, paddle.x);
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        printf("=");
    }
}

void drawBall(Ball ball) {
    printf("\033[%d;%dH", ball.y, ball.x);
    printf("O");
}

void drawBricks(Brick bricks[]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLUMNS; col++) {
            Brick brick = bricks[row * BRICK_COLUMNS + col];
            if (brick.isActive) {
                printf("\033[%d;%dH", row + 2, brick.x);
                printf("#");
            }
        }
    }
}

void moveBall(Ball *ball, Paddle paddle, Brick bricks[], int *score) {
    static double ballSpeedX = 1.0;
    static double ballSpeedY = -1.0;
    
    ball->x += ballSpeedX;
    ball->y += ballSpeedY;

    if (ball->x <= 1 || ball->x >= WIDTH) {
        ballSpeedX = -ballSpeedX;
    }

    int paddleCollision = checkCollision(ball, paddle);
    if (paddleCollision) {
        ballSpeedY = -ballSpeedY;
    }

    int brickCollisionIndex = checkBrickCollision(ball, bricks);
    if (brickCollisionIndex != -1) {
        bricks[brickCollisionIndex].isActive = 0; // Disable brick
        ballSpeedY = -ballSpeedY;
        (*score)++;
    }
}

int checkCollision(Ball *ball, Paddle paddle) {
    if (ball->y >= HEIGHT && ball->x >= paddle.x && ball->x <= paddle.x + PADDLE_WIDTH) {
        return 1; // Collision with paddle
    }
    return 0; // No collision
}

int checkBrickCollision(Ball *ball, Brick bricks[]) {
    for (int i = 0; i < BRICK_ROWS * BRICK_COLUMNS; i++) {
        Brick brick = bricks[i];
        if (brick.isActive && ball->x == brick.x && ball->y == brick.y) {
            return i; // Collision with brick
        }
    }
    return -1; // No collision
}

void clearScreen() {
    printf("\033[H\033[J");
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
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

char getch() {
    char ch;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void resetGame(Ball *ball, Paddle *paddle, Brick bricks[], int *score) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT - 1;
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;
    *score = 0;

    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLUMNS; col++) {
            bricks[row * BRICK_COLUMNS + col].x = col * 4 + 2;
            bricks[row * BRICK_COLUMNS + col].y = row + 2;
            bricks[row * BRICK_COLUMNS + col].isActive = 1;
        }
    }
}