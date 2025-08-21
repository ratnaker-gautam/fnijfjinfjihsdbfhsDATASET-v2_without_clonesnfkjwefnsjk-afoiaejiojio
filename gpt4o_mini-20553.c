//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 8
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define MAX_BRICKS (BRICK_ROWS * BRICK_COLS)

char screen[HEIGHT][WIDTH];
bool bricks[BRICK_ROWS][BRICK_COLS];
int ballX, ballY;
int paddleX;
int velocityX = 1;
int velocityY = -1;
int score = 0;

void initialize() {
    // Set up the screen and initialize bricks
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j] = true; // All bricks are initially present
        }
    }

    // Position the ball and paddle
    ballX = WIDTH / 2;
    ballY = HEIGHT - 2;
    paddleX = WIDTH / 2 - PADDLE_WIDTH / 2;
}

void draw() {
    // Draw the screen
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == ballY && x == ballX) {
                printf("O");
            } else if (y == HEIGHT - 1 && x >= paddleX && x < paddleX + PADDLE_WIDTH) {
                printf("=");
            } else if (y < BRICK_ROWS && bricks[y][x / (WIDTH / BRICK_COLS)]) {
                printf("#");
            } else {
                printf("%c", screen[y][x]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON; 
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

void update() {
    ballX += velocityX;
    ballY += velocityY;
    
    // Ball collision with left and right walls
    if (ballX <= 0 || ballX >= WIDTH - 1) {
        velocityX = -velocityX;
    }

    // Ball collision with top wall
    if (ballY <= 0) {
        velocityY = -velocityY;
    }

    // Ball collision with paddle
    if (ballY == HEIGHT - 1 && ballX >= paddleX && ballX < paddleX + PADDLE_WIDTH) {
        velocityY = -velocityY;
        score++;
    }

    // Ball collision with bricks
    if (ballY < BRICK_ROWS && bricks[ballY][ballX / (WIDTH / BRICK_COLS)]) {
        bricks[ballY][ballX / (WIDTH / BRICK_COLS)] = false;
        velocityY = -velocityY;
        score += 10; // Points for breaking a brick
    }

    // Check for game over
    if (ballY >= HEIGHT) {
        printf("Game Over! Your score: %d\n", score);
        exit(0);
    }
}

void movePaddle(int direction) {
    paddleX += direction;
    if (paddleX < 0)
        paddleX = 0;
    if (paddleX > WIDTH - PADDLE_WIDTH)
        paddleX = WIDTH - PADDLE_WIDTH;
}

int main() {
    initialize();
    
    while (true) {
        draw();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') movePaddle(-1);
            else if (ch == 'd') movePaddle(1);
            else if (ch == 'q') break; // Quit on 'q'
        }
        update();
        usleep(100000); // Control the speed of the game
    }

    return 0;
}