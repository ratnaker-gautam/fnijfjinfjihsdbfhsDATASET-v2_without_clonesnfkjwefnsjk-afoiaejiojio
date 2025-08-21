//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 1
#define PADDLE_HEIGHT 4
#define BALL 'O'
#define PADDLE '|'
#define EMPTY ' '

char board[HEIGHT][WIDTH];
int ballX, ballY;
int playerX, playerY, aiX, aiY;
int ballDirX = 1, ballDirY = 1;

// Function prototypes
void initBoard();
void drawBoard();
void updateBall();
void updateAI();
bool detectCollision(int x, int y);
void clearScreen();
int kbhit();
int getch();

int main() {
    initBoard();

    // Initial positions
    playerX = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    aiX = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;

    while (true) {
        drawBoard();
        usleep(100000); // Sleep for 100ms

        updateAI();
        updateBall();

        if (kbhit()) {
            char ch = getch();
            if (ch == 'w' && playerX > 0) playerX--;
            if (ch == 's' && playerX < HEIGHT - PADDLE_HEIGHT) playerX++;
            if (ch == 'q') break; // Quit the game
        }
    }

    return 0;
}

void initBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void drawBoard() {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerX && j < PADDLE_WIDTH) {
                board[i][j] = PADDLE;
            } else if (i >= aiX && i < aiX + PADDLE_HEIGHT && j == WIDTH - 1) {
                board[i][j] = PADDLE;
            } else if (i == ballY && j == ballX) {
                board[i][j] = BALL;
            } else {
                board[i][j] = EMPTY;
            }
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void updateBall() {
    ballX += ballDirX;
    ballY += ballDirY;

    if (ballY <= 0 || ballY >= HEIGHT - 1) {
        ballDirY *= -1; // Reverse the Y direction
    }
    
    // Collision with player paddle
    if (ballX == 0 && detectCollision(playerX, ballY)) {
        ballDirX = 1;
    }
    // Collision with AI paddle
    if (ballX == WIDTH - 1 && detectCollision(aiX, ballY)) {
        ballDirX = -1;
    }

    // Ball out of bounds
    if (ballX < 0 || ballX >= WIDTH) {
        ballX = WIDTH / 2;
        ballY = HEIGHT / 2;
    }
}

void updateAI() {
    // Simple AI: move AI paddle up or down based on ball's position
    if (ballY < aiX) {
        if (aiX > 0) aiX--;
    } else if (ballY >= aiX + PADDLE_HEIGHT) {
        if (aiX < HEIGHT - PADDLE_HEIGHT) aiX++;
    }
}

bool detectCollision(int paddleY, int ballY) {
    return (ballY >= paddleY && ballY < paddleY + PADDLE_HEIGHT);
}

void clearScreen() {
    printf("\033[H\033[J");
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

int getch(void) {
    int ch;
    struct termios oldt, newt;
    
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    
    return ch;
}