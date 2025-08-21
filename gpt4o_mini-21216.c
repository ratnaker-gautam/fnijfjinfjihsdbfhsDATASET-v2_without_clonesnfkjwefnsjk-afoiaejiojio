//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y, height;
} Paddle;

void setupTermios(int echo) {
    struct termios newt;

    tcgetattr(0, &newt);
    newt.c_lflag &= ~ICANON; // Disable buffered i/o
    if (echo) {
        newt.c_lflag |= ECHO; // Enable echo
    } else {
        newt.c_lflag &= ~ECHO; // Disable echo
    }
    tcsetattr(0, TCSANOW, &newt);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldfildes;
    char ch;
    int result;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldfildes = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldfildes | O_NONBLOCK);
    result = read(0, &ch, 1);
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldfildes);
    
    if (result < 0) return 0; // No input
    return 1; // Input available
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code for clearing the screen
}

void draw(const Ball *ball, const Paddle *player, const Paddle *ai) {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball->y && j == ball->x) {
                printf("O");
            } else if (j == player->x && i >= player->y && i < player->y + player->height) {
                printf("|");
            } else if (j == ai->x && i >= ai->y && i < ai->y + ai->height) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void updateAI(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y--;
    } else if (ball->y > ai->y + ai->height - 1) {
        ai->y++;
    }
}

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, HEIGHT / 2 - 1, 3};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - 1, 3};
    int ballVelocityX = 1, ballVelocityY = 1;

    setupTermios(0);
    
    while (1) {
        // Handle user input
        if (kbhit()) {
            char c = getchar();
            if (c == 'w' && player.y > 0) {
                player.y--;
            } else if (c == 's' && player.y < HEIGHT - player.height) {
                player.y++;
            } else if (c == 'q') {
                break; // Exit on 'q'
            }
        }

        // Update ball position
        ball.x += ballVelocityX;
        ball.y += ballVelocityY;

        // Ball collision with walls
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ballVelocityY = -ballVelocityY; // Reverse vertical direction
        }
        
        // Ball collision with paddles
        if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + player.height) {
            ballVelocityX = -ballVelocityX; // Reverse horizontal direction
        }
        if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + ai.height) {
            ballVelocityX = -ballVelocityX; // Reverse horizontal direction
        }

        // Update AI
        updateAI(&ball, &ai);

        // Draw the game
        draw(&ball, &player, &ai);

        usleep(80000); // control the game speed
    }

    setupTermios(1);
    return 0;
}