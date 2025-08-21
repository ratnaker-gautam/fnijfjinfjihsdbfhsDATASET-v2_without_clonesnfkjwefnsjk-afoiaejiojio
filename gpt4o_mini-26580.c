//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initBall(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}

void initPaddle(Paddle *paddle, int x) {
    paddle->x = x;
    paddle->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw(Ball ball, Paddle player, Paddle ai) {
    system("clear"); // clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball.y && j == ball.x) {
                printf("%c", BALL_CHAR);
            } else if (j == player.x && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else {
                printf("%c", EMPTY_CHAR);
            }
        }
        printf("\n");
    }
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

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void updatePaddle(Paddle *paddle, char direction) {
    if(direction == 'w' && paddle->y > 0) {
        paddle->y--;
    } else if(direction == 's' && paddle->y < HEIGHT - PADDLE_HEIGHT) {
        paddle->y++;
    }
}

void updateAi(Paddle *ai, Ball ball) {
    if(ball.y < ai->y) {
        ai->y--;
    } else if(ball.y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }
}

int main() {
    Ball ball;
    Paddle player, ai;
    int ballDirX = 1, ballDirY = 1;

    initBall(&ball);
    initPaddle(&player, 1);
    initPaddle(&ai, WIDTH - 2);

    while (1) {
        draw(ball, player, ai);

        if(kbhit()) {
            char direction = getchar();
            updatePaddle(&player, direction);
        }

        updateAi(&ai, ball);

        ball.x += ballDirX;
        ball.y += ballDirY;

        // Ball collision with top/bottom walls
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ballDirY *= -1; // reverse direction
        }

        // Ball collision with paddles
        if ((ball.x == player.x && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) || 
            (ball.x == ai.x && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT)) {
            ballDirX *= -1; // reverse direction
        }

        // Ball out of bounds (reset position)
        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            initBall(&ball); // reset ball position
            usleep(500000); // short delay before restarting
        }

        usleep(100000); // control the speed of the game
    }

    return 0;
}