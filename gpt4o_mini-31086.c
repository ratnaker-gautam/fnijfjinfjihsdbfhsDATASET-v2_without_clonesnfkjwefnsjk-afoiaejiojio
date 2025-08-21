//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 8

char screen[HEIGHT][WIDTH + 1];
int ballX, ballY, ballDx, ballDy;
int paddleX;
int bricks[BRICK_ROWS][BRICK_COLS];

struct termios original_termios;

void initialize_game() {
    ballX = WIDTH / 2;
    ballY = HEIGHT - 3;
    ballDx = 1;
    ballDy = -1;
    
    paddleX = WIDTH / 2 - PADDLE_WIDTH / 2;
    
    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            bricks[i][j] = 1; // All bricks are intact
}

void draw() {
    // Clear screen
    printf("\033[2J\033[H");
    
    // Draw bricks
    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            if (bricks[i][j])
                printf("\033[%d;%dH■", i + 1, j * 5 + 1);
    
    // Draw paddle
    printf("\033[%d;%dH", HEIGHT, paddleX + 1);
    for (int i = 0; i < PADDLE_WIDTH; i++)
        printf("■");
    
    // Draw ball
    printf("\033[%d;%dH●", ballY + 1, ballX + 1);
    
    // Reset cursor position
    printf("\033[%d;%dH", HEIGHT + 2, 1);
}

void update() {
    ballX += ballDx;
    ballY += ballDy;
    
    // Ball collision with walls
    if (ballX <= 0 || ballX >= WIDTH - 1)
        ballDx = -ballDx;
    if (ballY <= 0)
        ballDy = -ballDy;

    // Ball collision with paddle
    if (ballY == HEIGHT - 1 && ballX >= paddleX && ballX < paddleX + PADDLE_WIDTH)
        ballDy = -ballDy;

    // Ball collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j]) {
                if (ballY == i && ballX >= j * 5 && ballX < j * 5 + 4) {
                    bricks[i][j] = 0; // Brick is broken
                    ballDy = -ballDy;
                }
            }
        }
    }

    // Check if ball falls below the paddle
    if (ballY >= HEIGHT) {
        printf("Game Over!\n");
        exit(0);
    }
}

void setup_raw_mode() {
    tcgetattr(STDIN_FILENO, &original_termios);
    struct termios raw = original_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void reset_terminal_mode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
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

void handle_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddleX > 0) {
            paddleX--;
        }
        if (c == 'd' && paddleX < WIDTH - PADDLE_WIDTH) {
            paddleX++;
        }
    }
}

int main() {
    setup_raw_mode();
    initialize_game();

    while (1) {
        draw();
        handle_input();
        update();
        usleep(100000); // Sleep for a bit to control speed
    }

    reset_terminal_mode();
    return 0;
}