//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_LEN 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char screen[HEIGHT][WIDTH];
int paddleX, ballX, ballY, ballDirX, ballDirY, bricks[BRICK_ROWS][BRICK_COLS];

void init_game() {
    paddleX = WIDTH / 2 - PADDLE_LEN / 2;
    ballX = WIDTH / 2;
    ballY = HEIGHT - 2;
    ballDirX = 1;
    ballDirY = -1;

    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            bricks[i][j] = 1; // 1 means brick is present
}

void draw() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == paddleX && y == HEIGHT - 1)
                putchar('=');
            else if (x == ballX && y == ballY)
                putchar('O');
            else if (bricks[y / 2][x / 4] && y < BRICK_ROWS * 2)
                putchar('#');
            else
                putchar(' ');
        }
        putchar('\n');
    }
}

void update() {
    // Move the ball
    ballX += ballDirX;
    ballY += ballDirY;

    // Ball collision with walls
    if (ballX <= 0 || ballX >= WIDTH - 1) ballDirX *= -1; // left-right collision
    if (ballY <= 0) ballDirY *= -1; // top collision

    // Ball collision with paddle
    if (ballY == HEIGHT - 2 && ballX >= paddleX && ballX < paddleX + PADDLE_LEN)
        ballDirY *= -1;

    // Ball collision with bricks
    if (ballY < BRICK_ROWS * 2) {
        int brickX = ballX / 4;
        int brickY = ballY / 2;
        if (bricks[brickY][brickX]) {
            bricks[brickY][brickX] = 0; // remove brick
            ballDirY *= -1; // change direction
        }
    }

    // If the ball goes out of bounds
    if (ballY >= HEIGHT) {
        printf("Game Over!\n");
        exit(0);
    }
}

int kbhit(void) {
    struct termios oldt,
        newt;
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

void handle_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddleX > 0) paddleX--;
        if (c == 'd' && paddleX < WIDTH - PADDLE_LEN) paddleX++;
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

int main() {
    signal(SIGINT, SIG_DFL);
    init_game();
    while (1) {
        clear_screen();
        draw();
        handle_input();
        update();
        usleep(100000); // control game speed
    }
    return 0;
}