//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 4
#define BALL_SPEED_X 1
#define BALL_SPEED_Y 1

char screen[HEIGHT][WIDTH]; // Screen buffer
int ballX, ballY; // Ball position
int ballDirX, ballDirY; // Ball direction
int paddle1Y, paddle2Y; // Paddles' positions
int score1, score2; // Scores

void initGame() {
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    ballDirX = BALL_SPEED_X;
    ballDirY = BALL_SPEED_Y;
    paddle1Y = HEIGHT / 2 - PADDLE_SIZE / 2;
    paddle2Y = HEIGHT / 2 - PADDLE_SIZE / 2;
    score1 = 0;
    score2 = 0;
    
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            screen[i][j] = ' ';
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1)
                screen[i][j] = '-';
            else if (j == 0 || j == WIDTH - 1)
                screen[i][j] = '|';

            if (j == ballX && i == ballY) screen[i][j] = 'O'; // Draw ball
            
            if (j == 1 && i >= paddle1Y && i < paddle1Y + PADDLE_SIZE) 
                screen[i][j] = '#'; // Draw player paddle
            
            if (j == WIDTH - 2 && i >= paddle2Y && i < paddle2Y + PADDLE_SIZE) 
                screen[i][j] = '#'; // Draw AI paddle
        }
    }

    // Display Scores
    printf("Player 1: %d\t\tPlayer 2: %d\n", score1, score2);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            printf("%c", screen[i][j]);
        printf("\n");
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

    return ch;
}

void updateAI() {
    // Simple AI that follows the ball's Y position
    if (ballY < paddle2Y) {
        if (paddle2Y > 1) paddle2Y--;
    } else if (ballY > paddle2Y + PADDLE_SIZE - 1) {
        if (paddle2Y < HEIGHT - 1 - PADDLE_SIZE) paddle2Y++;
    }
}

void updateGame() {
    ballX += ballDirX;
    ballY += ballDirY;

    if (ballY <= 1 || ballY >= HEIGHT - 2) {
        ballDirY *= -1; // Bounce off top/bottom
    }

    if (ballX <= 2) {
        if (ballY >= paddle1Y && ballY < paddle1Y + PADDLE_SIZE) {
            ballDirX *= -1; // Bounce off player paddle
        } else {
            score2++;
            initGame(); // Reset game
        }
    }

    if (ballX >= WIDTH - 3) {
        if (ballY >= paddle2Y && ballY < paddle2Y + PADDLE_SIZE) {
            ballDirX *= -1; // Bounce off AI paddle
        } else {
            score1++;
            initGame(); // Reset game
        }
    }
}

void controlPlayer() {
    char ch = kbhit();
    if (ch == 'w' && paddle1Y > 1) {
        paddle1Y--; // Move up
    } else if (ch == 's' && paddle1Y < HEIGHT - 1 - PADDLE_SIZE) {
        paddle1Y++; // Move down
    }
}

int main() {
    initGame();
    while (1) {
        controlPlayer();
        updateAI();
        updateGame();
        draw();
        usleep(100000); // Sleep to slow down the game loop
    }
    return 0;
}