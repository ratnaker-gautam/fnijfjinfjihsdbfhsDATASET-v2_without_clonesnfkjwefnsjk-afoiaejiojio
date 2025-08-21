//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

char field[HEIGHT][WIDTH];
int ballX, ballY;
int ballVelX = 1, ballVelY = 1;
int paddleLeftY, paddleRightY;
int paddleHeight = 3;
int scoreLeft = 0, scoreRight = 0;

void initialize() {
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    paddleLeftY = (HEIGHT - paddleHeight) / 2;
    paddleRightY = (HEIGHT - paddleHeight) / 2;

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            field[i][j] = ' ';
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("-");
            } else if (j == 0) {
                printf("|");
            } else if (j == WIDTH - 1) {
                printf("|");
            } else if (i == ballY && j == ballX) {
                printf("O");
            } else if (j == 1 && i >= paddleLeftY && i < paddleLeftY + paddleHeight) {
                printf("#");
            } else if (j == WIDTH - 2 && i >= paddleRightY && i < paddleRightY + paddleHeight) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Score: %d - %d\n", scoreLeft, scoreRight);
}

void updateAI() {
    if (ballY < paddleRightY) {
        paddleRightY--;
    } else if (ballY >= paddleRightY + paddleHeight) {
        paddleRightY++;
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON & ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void movePaddle(char direction) {
    if (direction == 'w' && paddleLeftY > 1)
        paddleLeftY--;
    if (direction == 's' && paddleLeftY + paddleHeight < HEIGHT - 1)
        paddleLeftY++;
}

void updateBall() {
    ballX += ballVelX;
    ballY += ballVelY;

    // Check for collision with paddles
    if (ballX == 1 && ballY >= paddleLeftY && ballY < paddleLeftY + paddleHeight) {
        ballVelX = 1;
    }
    if (ballX == WIDTH - 2 && ballY >= paddleRightY && ballY < paddleRightY + paddleHeight) {
        ballVelX = -1;
    }
    
    // Check for collision with top and bottom walls
    if (ballY <= 0 || ballY >= HEIGHT - 1) {
        ballVelY = -ballVelY;
    }

    // Check for scoring
    if (ballX <= 0) {
        scoreRight++;
        initialize();
    }
    if (ballX >= WIDTH - 1) {
        scoreLeft++;
        initialize();
    }
}

int main() {
    initialize();
    
    while (1) {
        draw();
        
        if (kbhit()) {
            char key = getchar();
            if (key == 'w') movePaddle('w');
            if (key == 's') movePaddle('s');
            if (key == 'q') break; // Quit on 'q'
        }

        updateAI();
        updateBall();
        usleep(100000); // sleep for 100ms
    }

    return 0;
}