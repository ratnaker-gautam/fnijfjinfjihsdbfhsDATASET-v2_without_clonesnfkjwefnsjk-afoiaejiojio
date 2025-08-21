//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_WIDTH 5

int ballX, ballY, paddleX;
int ballDirX, ballDirY;
int bricks[WIDTH];
int score = 0;

void setup() {
    ballX = WIDTH / 2;
    ballY = HEIGHT - 2;
    paddleX = WIDTH / 2 - 2;
    ballDirX = 1;
    ballDirY = -1;

    for (int i = 0; i < WIDTH; i++) {
        bricks[i] = 1; // 1 means brick exists
    }
}

void draw() {
    system("clear"); // Clear the screen

    // Draw top border
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");

    // Draw game area
    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (x == ballX && y == ballY) {
                printf("O"); // Ball
            } else if (y == HEIGHT - 1 && x >= paddleX && x < paddleX + 5) {
                printf("="); // Paddle
            } else if (bricks[x] == 1 && y < HEIGHT - 1) {
                printf("x"); // Brick
            } else {
                printf(" ");
            }
        }
        printf("#\n");
    }

    // Draw bottom border
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");

    printf("Score: %d\n", score);
}

int kbhit() {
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
    ballX += ballDirX;
    ballY += ballDirY;

    // Ball collisions with walls
    if (ballX <= 0 || ballX >= WIDTH - 1) ballDirX *= -1;
    if (ballY <= 0) ballDirY *= -1;

    // Ball collisions with paddle
    if (ballY == HEIGHT - 2 && ballX >= paddleX && ballX < paddleX + 5) {
        ballDirY *= -1;
        score += 10;
    }

    // Ball falls off the bottom
    if (ballY >= HEIGHT) {
        printf("Game Over! Your score was: %d\n", score);
        exit(0);
    }

    // Ball collisions with bricks
    if (ballY < HEIGHT - 2 && bricks[ballX]) {
        ballDirY *= -1;
        bricks[ballX] = 0; // Remove brick
        score += 5;
    }
}

void movePaddle(char direction) {
    if(direction == 'a' && paddleX > 0) paddleX--;
    if(direction == 'd' && paddleX < WIDTH - 5) paddleX++;
}

void gameLoop() {
    draw();
    update();

    if (kbhit()) {
        char c = getchar();
        if (c == 'a' || c == 'd') movePaddle(c);
        if (c == 'q') {
            printf("Quitting the game.\n");
            exit(0);
        }
    }

    usleep(50000); // Control the game speed
    gameLoop(); // Recursive call
}

int main() {
    setup();
    gameLoop();
    return 0;
}