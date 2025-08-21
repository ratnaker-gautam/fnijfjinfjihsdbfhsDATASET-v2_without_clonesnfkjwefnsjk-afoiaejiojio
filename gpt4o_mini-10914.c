//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 2
#define PADDLE_WIDTH 7
#define PADDLE_HEIGHT 1
#define NUM_BRICKS 30

char screen[HEIGHT][WIDTH];
int paddleX = WIDTH / 2 - PADDLE_WIDTH / 2;
int ballX, ballY;
int ballDX = 1, ballDY = -1;
int bricks[NUM_BRICKS][2];
int score = 0;

void setupBricks() {
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i][0] = (i % (WIDTH / BRICK_WIDTH)) * BRICK_WIDTH;
        bricks[i][1] = (i / (WIDTH / BRICK_WIDTH)) * BRICK_HEIGHT;
    }
}

void initializeBall() {
    ballX = WIDTH / 2;
    ballY = HEIGHT - 3;
}

void initializeGame() {
    setupBricks();
    initializeBall();
}

void clearScreen() {
    printf("\033[H\033[J");
}

void drawScreen() {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ballY && j == ballX) {
                printf("O");
            } else if (i == HEIGHT - 2 && j >= paddleX && j < paddleX + PADDLE_WIDTH) {
                printf("=");
            } else {
                int isBrick = 0;
                for (int b = 0; b < NUM_BRICKS; b++) {
                    if (bricks[b][0] == j && bricks[b][1] == i) {
                        printf("#");
                        isBrick = 1;
                        break;
                    }
                }
                if (!isBrick) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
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

void updatePaddle(int direction) {
    paddleX += direction;
    if (paddleX < 0) paddleX = 0;
    if (paddleX > WIDTH - PADDLE_WIDTH) paddleX = WIDTH - PADDLE_WIDTH;
}

void updateBall() {
    ballX += ballDX;
    ballY += ballDY;

    // Check for collision with walls
    if (ballX <= 0 || ballX >= WIDTH - 1) {
        ballDX = -ballDX;
    }
    if (ballY <= 0) {
        ballDY = -ballDY;
    }

    // Check paddle collision
    if (ballY == HEIGHT - 3 && ballX >= paddleX && ballX < paddleX + PADDLE_WIDTH) {
        ballDY = -ballDY;
    }

    // Check brick collision
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i][0] != -1 && bricks[i][1] != -1) {
            if (ballY == bricks[i][1] && ballX >= bricks[i][0] && ballX < bricks[i][0] + BRICK_WIDTH) {
                ballDY = -ballDY;
                bricks[i][0] = -1; // Remove brick
                bricks[i][1] = -1;
                score += 10; // Increase score
            }
        }
    }

    // Check if ball fell down
    if (ballY >= HEIGHT - 1) {
        printf("Game Over! Your score: %d\n", score);
        exit(0);
    }
}

int main() {
    initializeGame();
    while (1) {
        drawScreen();
        if (kbhit()) {
            char c = getchar();
            if (c == 'a') updatePaddle(-1);
            if (c == 'd') updatePaddle(1);
            if (c == 'q') break;
        }
        updateBall();
        usleep(100000); // Control the speed of the game
    }
    
    return 0;
}