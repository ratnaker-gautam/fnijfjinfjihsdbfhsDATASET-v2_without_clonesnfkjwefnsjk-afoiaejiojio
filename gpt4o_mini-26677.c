//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1

char grid[HEIGHT][WIDTH];
int playerY = HEIGHT / 2 - PADDLE_HEIGHT / 2;
int aiY = HEIGHT / 2 - PADDLE_HEIGHT / 2;
int ballX = WIDTH / 2, ballY = HEIGHT / 2;
int ballDirX = 1, ballDirY = 1;
int playerScore = 0, aiScore = 0;

void clearScreen() {
    printf("\033[H\033[J");
}

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
}

void drawGrid() {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Player Score: %d  AI Score: %d\n", playerScore, aiScore);
}

void drawPaddle(int x, int y) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (y + i < HEIGHT) {
            grid[y + i][x] = '|';
        }
    }
}

void drawBall(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        grid[y][x] = 'O';
    }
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

void updateAI() {
    if (ballY < aiY) {
        aiY--;
    } else if (ballY > aiY + PADDLE_HEIGHT - 1) {
        aiY++;
    }

    // Keep AI paddle within screen bounds
    if (aiY < 0) aiY = 0;
    if (aiY > HEIGHT - PADDLE_HEIGHT) aiY = HEIGHT - PADDLE_HEIGHT;
}

void updateGame() {
    initGrid();
  
    // Update ball position
    ballX += ballDirX;
    ballY += ballDirY;

    // Check for ball collision with paddles
    if (ballX == 1 && ballY >= playerY && ballY < playerY + PADDLE_HEIGHT) {
        ballDirX = 1;
    } else if (ballX == WIDTH - 2 && ballY >= aiY && ballY < aiY + PADDLE_HEIGHT) {
        ballDirX = -1;
    } 

    // Check for ball collision with top and bottom walls
    if (ballY == 0 || ballY == HEIGHT - 1) {
        ballDirY *= -1;
    }

    // Check for scoring
    if (ballX < 0) {
        aiScore++;
        ballX = WIDTH / 2; 
        ballY = HEIGHT / 2; 
        ballDirX = 1; 
        ballDirY = 1; 
    } else if (ballX >= WIDTH) {
        playerScore++;
        ballX = WIDTH / 2; 
        ballY = HEIGHT / 2; 
        ballDirX = -1; 
        ballDirY = -1;
    }

    drawPaddle(0, playerY);
    drawPaddle(WIDTH - PADDLE_WIDTH, aiY);
    drawBall(ballX, ballY);
}

int main() {
    srand(time(NULL));
    while (1) {
        if (kbhit()) {
            char key = getchar();
            if (key == 'w' && playerY > 0) playerY--;
            if (key == 's' && playerY < HEIGHT - PADDLE_HEIGHT) playerY++;
            if (key == 'q') break; // Exit on 'q'
        }

        updateAI();
        updateGame();
        drawGrid();
        usleep(100000); // Control game speed
    }
    return 0;
}