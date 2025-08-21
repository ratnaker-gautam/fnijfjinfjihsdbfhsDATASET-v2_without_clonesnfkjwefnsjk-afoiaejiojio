//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int y; // Top position of the paddle
} Paddle;

char display[HEIGHT][WIDTH];
Ball ball;
Paddle player, ai;

void initialize() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;

    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    memset(display, EMPTY_CHAR, sizeof(display));
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball.y && j == ball.x) {
                putchar(BALL_CHAR);
            } else if (j == 1 && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                putchar(PADDLE_CHAR);
            } else if (j == WIDTH - 2 && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                putchar(PADDLE_CHAR);
            } else {
                putchar(display[i][j]);
            }
        }
        putchar('\n');
    }
}

void update_ball() {
    // Bounce off the top and bottom walls
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dy *= -1;
    }

    // Bounce off paddles
    if (ball.x == 2 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ball.dx *= -1;
    } else if (ball.x == WIDTH - 3 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ball.dx *= -1;
    }

    // Move ball
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Reset if the ball goes out
    if (ball.x < 0 || ball.x >= WIDTH) {
        initialize(); // Restart the game
    }
}

void update_ai() {
    if (ball.y < ai.y) {
        ai.y = ai.y > 0 ? ai.y - 1 : 0; // Move up
    } else if (ball.y >= ai.y + PADDLE_HEIGHT) {
        ai.y = ai.y < HEIGHT - PADDLE_HEIGHT ? ai.y + 1 : HEIGHT - PADDLE_HEIGHT; // Move down
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void move_player() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && player.y > 0) {
            player.y--;
        } else if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
            player.y++;
        }
    }
}

int main() {
    initialize();
    while (1) {
        update_ball();
        move_player();
        update_ai();
        draw();
        usleep(100000); // Adjust speed of game
    }
    return 0;
}