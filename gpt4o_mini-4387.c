//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 5
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void setupGame(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1;
    player->y = (HEIGHT - PADDLE_HEIGHT) / 2;
    ai->x = WIDTH - 2;
    ai->y = (HEIGHT - PADDLE_HEIGHT) / 2;
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}

void draw(Paddle player, Paddle ai, Ball ball) {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == player.x && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                printf("#");
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                printf("#");
            } else if (j == ball.x && i == ball.y) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int result = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return result == 1 ? ch : -1;
}

void updatePaddle(Paddle *paddle, int direction) {
    paddle->y += direction;
    if (paddle->y < 0) paddle->y = 0;
    if (paddle->y > HEIGHT - PADDLE_HEIGHT) paddle->y = HEIGHT - PADDLE_HEIGHT;
}

void updateAI(Paddle *ai, Ball ball) {
    if (ball.y < ai->y) {
        ai->y -= BALL_SPEED;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y += BALL_SPEED;
    }
    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - PADDLE_HEIGHT) ai->y = HEIGHT - PADDLE_HEIGHT;
}

int main() {
    Paddle player, ai;
    Ball ball;
    int ballDirectionX = 1, ballDirectionY = 1;

    setupGame(&player, &ai, &ball);

    while (1) {
        draw(player, ai, ball);
        usleep(100000); // Sleep for a short while to control speed

        // Handle keyboard inputs
        int key = kbhit();
        if (key != -1) {
            switch (key) {
                case 'w':
                    updatePaddle(&player, -BALL_SPEED);
                    break;
                case 's':
                    updatePaddle(&player, BALL_SPEED);
                    break;
                case 'q':
                    exit(0); // Quit on 'q'
            }
        }

        // Update AI paddle position
        updateAI(&ai, ball);

        // Update ball position
        ball.x += ballDirectionX;
        ball.y += ballDirectionY;

        // Check for ball collisions with paddles
        if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ballDirectionX = 1; // Ball hits player paddle, direct ball
        } else if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ballDirectionX = -1; // Ball hits AI paddle, direct ball
        }

        // Check for ball collisions with walls
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ballDirectionY *= -1; // Reverse Y direction
        }

        // Check if ball goes out of bounds
        if (ball.x <= 0 || ball.x >= WIDTH) {
            ball.x = WIDTH / 2; // Reset ball position
            ball.y = HEIGHT / 2;
            ballDirectionX = (ballDirectionX == 1) ? -1 : 1; // Change direction
        }
    }

    return 0;
}