//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4

typedef struct {
    int x, y, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void clearScreen() {
    printf("\033[H\033[J");
}

void draw(Ball ball, Paddle player, Paddle ai) {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("-");  // Top and bottom borders
            } else if (j == 0) {
                printf("|");  // Left border
            } else if (j == WIDTH - 1) {
                printf("|");  // Right border
            } else if (i == ball.y && j == ball.x) {
                printf("O");  // Ball
            } else if (j == player.x && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                printf("#");  // Player paddle
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                printf("#");  // AI paddle
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("\n");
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

void updateAI(Paddle *ai, Ball ball) {
    if (ball.y < ai->y && ai->y > 1) {  // Move up
        ai->y -= 1;
    } else if (ball.y >= ai->y + PADDLE_HEIGHT && ai->y + PADDLE_HEIGHT < HEIGHT - 1) {  // Move down
        ai->y += 1;
    }
}

int main() {
    Ball ball = { WIDTH / 2, HEIGHT / 2, 1 };
    Paddle player = { 2, HEIGHT / 2 - PADDLE_HEIGHT / 2 };
    Paddle ai = { WIDTH - 3, HEIGHT / 2 - PADDLE_HEIGHT / 2 };

    int ball_dx = 1; // Ball horizontal direction
    int ball_dy = 1; // Ball vertical direction

    while (1) {
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'w' && player.y > 1) {
                player.y -= 1;  // Move player paddle up
            } else if (ch == 's' && player.y + PADDLE_HEIGHT < HEIGHT - 1) {
                player.y += 1;  // Move player paddle down
            } else if (ch == 'q') {
                break;  // Quit game
            }
        }

        updateAI(&ai, ball);

        // Update ball position
        ball.x += ball_dx;
        ball.y += ball_dy;

        // Check for collision with top and bottom
        if (ball.y <= 1 || ball.y >= HEIGHT - 2) {
            ball_dy *= -1;  // Reverse vertical direction
        }

        // Check for collision with paddles
        if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ball_dx *= -1;  // Reverse horizontal direction
        }

        if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ball_dx *= -1;  // Reverse horizontal direction
        }

        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            ball.x = WIDTH / 2;  // Reset ball position after a miss
            ball.y = HEIGHT / 2;
            ball_dx *= -1;  // Change direction
        }

        draw(ball, player, ai);
        usleep(100000);  // Slow down the game
    }
    return 0;
}