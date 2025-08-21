//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 80
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '#'
#define EMPTY_SPACE ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Ball ball;
Paddle player, ai;

void init() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    player.x = 2;
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai.x = WIDTH - 3;
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == ball.x && i == ball.y) {
                printf("%c", BALL_CHAR);
            } else if (j == player.x && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else {
                printf("%c", EMPTY_SPACE);
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int re;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    re = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (re == 1) ? ch : 0;
}

void update_ball(int *dx, int *dy) {
    // Check for collisions with walls
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) *dy *= -1;
    
    // Check for paddle collisions
    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT)
        *dx *= -1;
    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT)
        *dx *= -1;

    ball.x += *dx;
    ball.y += *dy;
}

void update_ai() {
    if (ball.y < ai.y) {
        if (ai.y > 0) ai.y--;
    } else if (ball.y >= ai.y + PADDLE_HEIGHT) {
        if (ai.y < HEIGHT - PADDLE_HEIGHT) ai.y++;
    }
}

int main() {
    int dx = 1, dy = 1;

    init();

    while (1) {
        draw();
        if (kbhit()) {
            char ch = kbhit();
            if (ch == 'w' && player.y > 0) player.y--;
            if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
        }

        update_ball(&dx, &dy);
        update_ai();
        usleep(50000); // Sleep for 50ms for a decent framerate
    }

    return 0;
}