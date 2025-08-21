//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '
#define AI_SPEED 2

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    char screen[HEIGHT][WIDTH];
    memset(screen, EMPTY_CHAR, sizeof(screen));

    // Draw ball
    screen[ball->y][ball->x] = BALL_CHAR;

    // Draw player paddle
    for (int i = -1; i <= 1; i++) {
        if (player->y + i >= 0 && player->y + i < HEIGHT) {
            screen[player->y + i][player->x] = PADDLE_CHAR;
        }
    }

    // Draw AI paddle
    for (int i = -1; i <= 1; i++) {
        if (ai->y + i >= 0 && ai->y + i < HEIGHT) {
            screen[ai->y + i][ai->x] = PADDLE_CHAR;
        }
    }

    // Print the game screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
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

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void updateBall(Ball *ball, Paddle *player, Paddle *ai, int *ballDirectionX, int *ballDirectionY) {
    ball->x += *ballDirectionX;
    ball->y += *ballDirectionY;

    // Bounce off the top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        *ballDirectionY *= -1;
    }

    // Bounce off the paddles
    if (ball->x == player->x && ball->y >= player->y - 1 && ball->y <= player->y + 1) {
        *ballDirectionX *= -1;
    }

    if (ball->x == ai->x && ball->y >= ai->y - 1 && ball->y <= ai->y + 1) {
        *ballDirectionX *= -1;
    }

    // Reset ball if it goes beyond paddles
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void aiMove(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y = (ai->y - AI_SPEED >= 0) ? ai->y - AI_SPEED : 0;
    } else if (ball->y > ai->y) {
        ai->y = (ai->y + AI_SPEED < HEIGHT) ? ai->y + AI_SPEED : HEIGHT - 1;
    }
}

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2};
    int ballDirectionX = 1;
    int ballDirectionY = 1;

    while (1) {
        clearScreen();
        draw(&ball, &player, &ai);
        
        if (kbhit()) { 
            char c = getchar();
            if (c == 'w' && player.y > 1) player.y--;
            else if (c == 's' && player.y < HEIGHT - 2) player.y++;
            else if (c == 'q') break; // Quit game
        }

        aiMove(&ball, &ai);
        updateBall(&ball, &player, &ai, &ballDirectionX, &ballDirectionY);
        
        usleep(100000); // Game speed control
    }

    return 0;
}