//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 10
#define PADDLE_HEIGHT 3

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

char field[HEIGHT][WIDTH];

void initializeField() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            field[i][j] = ' ';
        }
    }
}

void drawField(Paddle player, Paddle ai, Ball ball) {
    initializeField();

    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (player.y + i < HEIGHT) field[player.y + i][player.x] = '|';
        if (ai.y + i < HEIGHT) field[ai.y + i][ai.x] = '|';
    }

    // Draw ball
    field[ball.y][ball.x] = 'O';

    // Print field
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", field[i][j]);
        }
        printf("\n");
    }
}

void updateBall(Ball *ball, Paddle *player, Paddle *ai, int *ballDirX, int *ballDirY) {
    ball->x += *ballDirX;
    ball->y += *ballDirY;

    // Check for wall collision
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        *ballDirY = -(*ballDirY);
    }

    // Check for paddle collision 
    if (ball->x == player->x && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        *ballDirX = -(*ballDirX);
    }
    if (ball->x == ai->x && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        *ballDirX = -(*ballDirX);
    }

    // Check for score
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void moveAiPaddle(Ball ball, Paddle *ai) {
    if (ball.y < ai->y) {
        ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }

    // Keep AI paddle within bounds
    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - PADDLE_HEIGHT) ai->y = HEIGHT - PADDLE_HEIGHT;
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return res;
}

int main() {
    Paddle player = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2};

    int ballDirX = 1;
    int ballDirY = 1;

    while (1) {
        drawField(player, ai, ball);

        // Move AI paddle
        moveAiPaddle(ball, &ai);

        // Update ball position
        updateBall(&ball, &player, &ai, &ballDirX, &ballDirY);

        // Player control
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'w' && player.y > 0) player.y--;
            if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
            if (ch == 'q') break; // quit the game
        }

        usleep(100000); // Sleep for 0.1 seconds
    }

    printf("The game has ended, until next time!\n");
    return 0;
}