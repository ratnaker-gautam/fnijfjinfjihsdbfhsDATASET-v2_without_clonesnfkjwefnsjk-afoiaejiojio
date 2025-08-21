//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void clearScreen() {
    printf("\033[H\033[J");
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

void draw(Ball ball, Paddle player, Paddle ai) {
    clearScreen();
    char screen[HEIGHT][WIDTH + 1];

    // Initialize screen with spaces
    for (int i = 0; i < HEIGHT; i++) {
        memset(screen[i], ' ', WIDTH);
        screen[i][WIDTH] = '\0';
    }

    // Draw paddles and ball
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (player.y + i >= 0 && player.y + i < HEIGHT) {
            screen[player.y + i][player.x] = '|';
        }
        if (ai.y + i >= 0 && ai.y + i < HEIGHT) {
            screen[ai.y + i][ai.x] = '|';
        }
    }
    
    if (ball.y >= 0 && ball.y < HEIGHT) {
        screen[ball.y][ball.x] = 'O';
    }

    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

void updateAI(Ball ball, Paddle *ai) {
    if (ball.y < ai->y) {
        ai->y -= 1; // Move up
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y += 1; // Move down
    }
}

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    
    int ballVelX = BALL_SPEED;
    int ballVelY = BALL_SPEED;

    while (1) {
        draw(ball, player, ai);

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'w' && player.y > 0) {
                player.y -= 1; // Move player up
            }
            if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
                player.y += 1; // Move player down
            }
            if (ch == 'q') {
                break; // Quit the game
            }
        }

        updateAI(ball, &ai);

        ball.x += ballVelX;
        ball.y += ballVelY;

        // Bounce off top and bottom walls
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ballVelY = -ballVelY;
        }

        // Check for paddle collision
        if (ball.x == player.x && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ballVelX = -ballVelX;
        }
        if (ball.x == ai.x && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ballVelX = -ballVelX;
        }

        // Reset ball if it goes out of bounds
        if (ball.x < 0 || ball.x >= WIDTH) {
            ball = (Ball){WIDTH / 2, HEIGHT / 2}; // Reset ball position
            ballVelX = -ballVelX; // Reverse direction
        }

        usleep(100000); // Delay for a while
    }
    
    return 0;
}