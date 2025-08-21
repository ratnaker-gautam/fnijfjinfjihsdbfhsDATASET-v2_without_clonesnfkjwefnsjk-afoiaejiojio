//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 6
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define BRICK_WIDTH 4
#define BRICK_HEIGHT 2
#define MAX_BALLS 1

char screen[HEIGHT][WIDTH + 1];
int paddleX, ballX, ballY, ballDirX, ballDirY;
int bricks[BRICK_ROWS][BRICK_COLS];
int score = 0;

void init_game() {
    // Initialize the paddle position
    paddleX = WIDTH / 2 - PADDLE_WIDTH / 2;
    
    // Initialize the ball position
    ballX = WIDTH / 2;
    ballY = HEIGHT - 3;
    ballDirX = 1;
    ballDirY = -1;

    // Initialize the bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j] = 1; // 1 means brick is present
        }
    }
    memset(screen, ' ', sizeof(screen));
}

void draw() {
    // Clear screen
    printf("\033[H\033[J");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddleX && j < paddleX + PADDLE_WIDTH) {
                screen[i][j] = '=';
            } else if (i == ballY && j == ballX) {
                screen[i][j] = 'O';
            } else {
                screen[i][j] = ' ';
                for (int r = 0; r < BRICK_ROWS; r++) {
                    for (int c = 0; c < BRICK_COLS; c++) {
                        if (bricks[r][c] == 1 && i < r * BRICK_HEIGHT + BRICK_HEIGHT && i >= r * BRICK_HEIGHT && j >= c * BRICK_WIDTH && j < c * BRICK_WIDTH + BRICK_WIDTH) {
                            screen[i][j] = '#';
                        }
                    }
                }
            }
        }
        screen[i][WIDTH] = '\0'; // Null-terminate the string for printing
        printf("%s\n", screen[i]);
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int r;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    r = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (r == 1) {
        return ch;
    }
    return 0;
}

void check_collision() {
    if (ballX < 0 || ballX >= WIDTH) ballDirX *= -1; // Bounce off left/right walls
    if (ballY < 0) ballDirY *= -1; // Bounce off roof

    // Paddle collision
    if (ballY == HEIGHT - 2 && ballX >= paddleX && ballX < paddleX + PADDLE_WIDTH) {
        ballDirY *= -1;
    }

    // Brick collision
    if (ballY < HEIGHT - 2) {
        for (int r = 0; r < BRICK_ROWS; r++) {
            for (int c = 0; c < BRICK_COLS; c++) {
                if (bricks[r][c] == 1) {
                    if (ballY >= r * BRICK_HEIGHT && ballY < (r + 1) * BRICK_HEIGHT &&
                        ballX >= c * BRICK_WIDTH && ballX < (c + 1) * BRICK_WIDTH) {
                        bricks[r][c] = 0; // Destroy the brick
                        score += 10; // Increment score
                        ballDirY *= -1; // Bounce the ball
                    }
                }
            }
        }
    }
}

int main() {
    time_t t;
    srand((unsigned)time(&t));
    
    init_game();
    
    while (1) {
        draw();
        check_collision();
        
        ballX += ballDirX;
        ballY += ballDirY;

        int ch = kbhit();
        if (ch != 0) {
            if (ch == 'a' && paddleX > 0) {
                paddleX -= 2;
            } else if (ch == 'd' && paddleX < WIDTH - PADDLE_WIDTH) {
                paddleX += 2;
            } else if (ch == 'q') {
                break; // Quit game
            }
        }
        
        usleep(100000); // Control game speed
    }

    printf("Game Over! Your final score: %d\n", score);
    return 0;
}