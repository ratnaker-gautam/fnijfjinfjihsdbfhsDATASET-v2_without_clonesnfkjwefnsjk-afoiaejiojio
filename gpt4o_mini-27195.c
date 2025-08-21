//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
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
    int oldf;
    char ch;
    int isavailable;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    isavailable = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return isavailable;
}

void drawGame(Ball *ball, Paddle *player, Paddle *ai) {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) {
                if (i >= player->y && i < player->y + PADDLE_HEIGHT)
                    printf("|");
                else
                    printf(" ");
            } else if (j == WIDTH - 1) {
                if (i >= ai->y && i < ai->y + PADDLE_HEIGHT)
                    printf("|");
                else
                    printf(" ");
            } else if (i == ball->y && j == ball->x) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Use W to move up, S to move down.\n");
}

void AIControl(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y--;
    } else if (ball->y >= ai->y + PADDLE_HEIGHT) {
        ai->y++;
    }
}

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {0, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    
    int ballDirX = BALL_SPEED;
    int ballDirY = BALL_SPEED;

    while (1) {
        // Move ball
        ball.x += ballDirX;
        ball.y += ballDirY;

        // Collision with top and bottom walls
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ballDirY = -ballDirY;
        }

        // Collision with paddles
        if (ball.x == 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ballDirX = -ballDirX;
        }
        if (ball.x == WIDTH - 2 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ballDirX = -ballDirX;
        }

        // Input handling
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'w' && player.y > 0) player.y--;
            if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
        }

        // Move AI
        AIControl(&ball, &ai);

        // Draw the game
        drawGame(&ball, &player, &ai);
        
        usleep(100000); // sleep for a bit
    }

    return 0;
}