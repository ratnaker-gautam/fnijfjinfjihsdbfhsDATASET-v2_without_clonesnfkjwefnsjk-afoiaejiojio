//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

// Game objects
char ball = 'O';
char paddle = '#';
int ballX, ballY;
int ballVelocityX = 1; // Ball's horizontal velocity
int ballVelocityY = 1; // Ball's vertical velocity

int playerPaddleY;
int aiPaddleY;

// Function declarations
void initialize();
void draw();
void input();
void logic();
int kbhit();
char getch();
void aiMovement();

int main() {
    initialize();

    while (1) {
        draw();
        input();
        logic();
        aiMovement();
        usleep(100000); // Control the speed of the game
    }

    return 0;
}

void initialize() {
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    playerPaddleY = HEIGHT / 2;
    aiPaddleY = HEIGHT / 2;
}

void draw() {
    system("clear"); // Clear the terminal

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0) {
                // Left border (Player's paddle)
                if (y >= playerPaddleY - 1 && y <= playerPaddleY + 1) {
                    printf("%c", paddle);
                } else {
                    printf(" ");
                }
            } else if (x == WIDTH - 1) {
                // Right border (AI's paddle)
                if (y >= aiPaddleY - 1 && y <= aiPaddleY + 1) {
                    printf("%c", paddle);
                } else {
                    printf(" ");
                }
            } else if (x == ballX && y == ballY) {
                printf("%c", ball);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void input() {
    if (kbhit()) {
        char current = getch();
        if (current == 'w' && playerPaddleY > 1) {
            playerPaddleY--;
        } else if (current == 's' && playerPaddleY < HEIGHT - 2) {
            playerPaddleY++;
        }
    }
}

void logic() {
    // Ball movement
    ballX += ballVelocityX;
    ballY += ballVelocityY;

    // Collision with top and bottom
    if (ballY <= 0 || ballY >= HEIGHT - 1) {
        ballVelocityY *= -1;
    }

    // Collision with paddles
    if (ballX == 1 && ballY >= playerPaddleY - 1 && ballY <= playerPaddleY + 1) {
        ballVelocityX *= -1;
    } else if (ballX == WIDTH - 2 && ballY >= aiPaddleY - 1 && ballY <= aiPaddleY + 1) {
        ballVelocityX *= -1;
    }

    // Reset ball if it goes out of bounds
    if (ballX < 0 || ballX >= WIDTH) {
        ballX = WIDTH / 2;
        ballY = HEIGHT / 2;
    }
}

void aiMovement() {
    if (ballY < aiPaddleY) {
        aiPaddleY--;
    } else if (ballY > aiPaddleY + 1) {
        aiPaddleY++;
    }
    // Keep the AI paddle within bounds
    if (aiPaddleY < 1) aiPaddleY = 1;
    if (aiPaddleY > HEIGHT - 2) aiPaddleY = HEIGHT - 2;
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt; newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt; newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}