//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

char ball;
int ballX, ballY, ballDirX, ballDirY;
int playerPaddleY, aiPaddleY;

void setup() {
    ball = 'O';
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    ballDirX = 1;
    ballDirY = 1;
    playerPaddleY = HEIGHT / 2;
    aiPaddleY = HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 && y >= playerPaddleY - 1 && y <= playerPaddleY + 1)
                printf("|");
            else if (x == WIDTH - 1 && y >= aiPaddleY - 1 && y <= aiPaddleY + 1)
                printf("|");
            else if (x == ballX && y == ballY)
                printf("%c", ball);
            else
                printf(" ");
        }
        printf("\n");
    }
    printf("Controls: W (up), S (down), Exit: Q\n");
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void updateAI() {
    if (aiPaddleY < ballY - 1 && aiPaddleY + 1 < HEIGHT) {
        aiPaddleY++;
    } else if (aiPaddleY > ballY + 1 && aiPaddleY - 1 >= 0) {
        aiPaddleY--;
    }
}

void update() {
    if (ballX == 0 || ballX == WIDTH - 1) ballDirX *= -1;
    if (ballY == 0 || ballY == HEIGHT - 1) ballDirY *= -1;

    ballX += ballDirX;
    ballY += ballDirY;

    if (ballX == 1 && ballY >= playerPaddleY - 1 && ballY <= playerPaddleY + 1) 
        ballDirX = 1;
    else if (ballX == WIDTH - 2 && ballY >= aiPaddleY - 1 && ballY <= aiPaddleY + 1)
        ballDirX = -1;
}

void controlPlayer() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && playerPaddleY > 1) playerPaddleY--;
        else if (ch == 's' && playerPaddleY < HEIGHT - 2) playerPaddleY++;
        else if (ch == 'q') exit(0);
    }
}

int main() {
    setup();
    while (1) {
        draw();
        controlPlayer();
        updateAI();
        update();
        usleep(100000); // Sleep for 100 ms
    }
    return 0;
}