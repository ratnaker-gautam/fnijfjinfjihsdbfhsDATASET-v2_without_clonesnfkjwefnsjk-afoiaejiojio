//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 2
#define MAX_BRICKS 20

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int alive;
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[MAX_BRICKS];
int brickCount;
int score;

void initGame() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    score = 0;

    // Initialize bricks
    brickCount = 0;
    for (int i = 0; i < MAX_BRICKS; i++) {
        bricks[i].alive = 0;
    }

    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 10; col++) {
            if (brickCount < MAX_BRICKS) {
                bricks[brickCount].x = col * BRICK_WIDTH;
                bricks[brickCount].y = row * BRICK_HEIGHT;
                bricks[brickCount].alive = 1;
                brickCount++;
            }
        }
    }
}

void drawGame() {
    // Clear the screen
    system("clear");
    printf("Score: %d\n", score);

    // Draw the bricks
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].alive) {
            printf("\033[%d;%dH#####", bricks[i].y, bricks[i].x);
        }
    }

    // Draw the paddle
    printf("\033[%d;%dH-------", HEIGHT - 1, paddle.x);

    // Draw the ball
    printf("\033[%d;%dHO", ball.y, ball.x);
    fflush(stdout);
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
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void updateBall() {
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        // Change direction
        ball.x = (ball.x <= 0) ? 1 : WIDTH - 2;
    }
    if (ball.y <= 0) {
        // Change direction
        ball.y = 1;
    }
    if (ball.y == HEIGHT - 1) {
        // Game over
        printf("\033[%d;0HGame Over! Your score: %d\n", HEIGHT + 2, score);
        exit(0);
    }

    // Check for paddle collision
    if (ball.y == HEIGHT - 2 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.y -= 1;
        score += 10;
    }

    // Move ball
    ball.y += 1;
}

void updateBricks() {
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].alive && ball.x >= bricks[i].x && ball.x < bricks[i].x + BRICK_WIDTH && ball.y >= bricks[i].y && ball.y < bricks[i].y + BRICK_HEIGHT) {
            bricks[i].alive = 0; // Destroy the brick
            ball.y -= 1; // Bounce back
            score += 20;
        }
    }
}

void movePaddle(int direction) {
    if (direction == -1 && paddle.x > 0) {
        paddle.x -= 1; // Move left
    }
    if (direction == 1 && paddle.x < WIDTH - PADDLE_WIDTH) {
        paddle.x += 1; // Move right
    }
}

int main() {
    initGame();
    while (1) {
        drawGame();
        updateBall();
        updateBricks();
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                movePaddle(-1);
            } else if (ch == 'd') {
                movePaddle(1);
            }
        }
        
        usleep(100000); // Control the speed
    }
    return 0;
}