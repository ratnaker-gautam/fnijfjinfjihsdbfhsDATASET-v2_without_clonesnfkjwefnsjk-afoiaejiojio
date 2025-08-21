//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK '#'
#define EMPTY ' '
#define PADDLE '='
#define BALL 'o'

char grid[HEIGHT][WIDTH];
int ballX, ballY, ballDirX, ballDirY;
int paddleX;
int score;

void init() {
    // Initialize grid and objects
    for (int y = 0; y < HEIGHT; ++y)
        for (int x = 0; x < WIDTH; ++x)
            grid[y][x] = EMPTY;

    for (int y = 2; y < 6; ++y) // Create some bricks
        for (int x = 2; x < WIDTH - 2; ++x)
            grid[y][x] = BRICK;

    ballX = WIDTH / 2;
    ballY = HEIGHT - 3;
    ballDirX = 1; // Move right
    ballDirY = -1; // Move up
    paddleX = WIDTH / 2 - 2; // Paddle starting position
    score = 0;
}

void draw() {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (y == ballY && x == ballX)
                printf("%c", BALL);
            else if (y == HEIGHT - 1 && x >= paddleX && x < paddleX + 5)
                printf("%c", PADDLE);
            else
                printf("%c", grid[y][x]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) { // Check for keyboard hit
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

    return (r > 0) ? ch : 0;
}

void updateBall() {
    // Update ball position
    ballX += ballDirX;
    ballY += ballDirY;

    // Check for collision with walls
    if (ballX <= 0 || ballX >= WIDTH - 1) 
        ballDirX *= -1; // Bounce off left/right walls
    if (ballY <= 0) 
        ballDirY *= -1; // Bounce off top wall
    if (ballY >= HEIGHT) {
        // Ball falls off:
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }

    // Check collision with paddle
    if (ballY == HEIGHT - 2 && ballX >= paddleX && ballX < paddleX + 5) {
        ballDirY *= -1; // Bounce off paddle
        score++;
    }

    // Check collision with bricks
    if (ballY < HEIGHT - 2 && grid[ballY][ballX] == BRICK) {
        grid[ballY][ballX] = EMPTY; // Break the brick
        ballDirY *= -1; // Bounce the ball
        score++;
    }
}

int main() {
    init();
    
    while (1) {
        draw();
        updateBall();

        // Handle paddle movement
        int ch = kbhit();
        if (ch == 'a' && paddleX > 0) paddleX--; // Move left
        if (ch == 'd' && paddleX < WIDTH - 5) paddleX++; // Move right

        usleep(100000); // Sleep to slow down the game loop
    }

    return 0;
}