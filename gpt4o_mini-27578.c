//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '

char field[HEIGHT][WIDTH];
int ballX, ballY;
int ballDirX, ballDirY;
int playerPaddleY, aiPaddleY;

void initializeGame() {
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    ballDirX = 1;
    ballDirY = 1;
    playerPaddleY = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    aiPaddleY = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            field[i][j] = EMPTY_CHAR;
        }
    }
}

void drawField() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(field[i][j]);
        }
        putchar('\n');
    }
}

void placeObjects() {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (playerPaddleY + i < HEIGHT)
            field[playerPaddleY + i][0] = PADDLE_CHAR;
        
        if (aiPaddleY + i < HEIGHT)
            field[aiPaddleY + i][WIDTH - 1] = PADDLE_CHAR;
    }
    field[ballY][ballX] = BALL_CHAR;
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void movePlayerPaddle(char direction) {
    if (direction == 'w' && playerPaddleY > 0) 
        playerPaddleY--;
    else if (direction == 's' && playerPaddleY + PADDLE_HEIGHT < HEIGHT)
        playerPaddleY++;
}

void moveBall() {
    if (ballY + ballDirY >= HEIGHT || ballY + ballDirY < 0) 
        ballDirY *= -1;

    if (ballX + ballDirX == 0 || ballX + ballDirX == WIDTH - 1) {
        if ((ballY >= aiPaddleY) && (ballY <= aiPaddleY + PADDLE_HEIGHT)) 
            ballDirX *= -1;
        else 
            ballX = WIDTH / 2, ballY = HEIGHT / 2; // Reset ball position
    }

    ballX += ballDirX;
    ballY += ballDirY;
}

void moveAI() {
    if (ballY < aiPaddleY) 
        aiPaddleY--;
    else if (ballY > aiPaddleY + PADDLE_HEIGHT - 1) 
        aiPaddleY++;
}

int main() {
    initializeGame();

    while (1) {
        drawField();
        placeObjects();

        if (kbhit()) {
            char c = getchar();
            if (c == 'w' || c == 's') 
                movePlayerPaddle(c);
        }

        moveBall();
        moveAI();
        
        usleep(100000); // Sleep for a while
    }

    return 0;
}