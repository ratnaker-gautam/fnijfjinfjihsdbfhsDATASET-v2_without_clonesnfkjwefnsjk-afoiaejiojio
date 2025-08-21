//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALLOO_CHAR 'O'
#define PADDLE_CHAR '#'
#define AI_PADDLE_CHAR '='
#define EMPTY_CHAR ' '

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
} Paddle;

Ball ball;
Paddle player;
Paddle ai;
int ball_dx = 1;  // Ball movement in x direction
int ball_dy = 1;  // Ball movement in y direction

void setup() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    player.x = 1;
    player.y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    ai.x = WIDTH - 2;
    ai.y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
}

void draw() {
    printf("\033[H\033[J");  // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == ball.x && i == ball.y) {
                printf("%c", BALLOO_CHAR);
            } else if (j == player.x && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                printf("%c", AI_PADDLE_CHAR);
            } else {
                printf("%c", EMPTY_CHAR);
            }
        }
        printf("\n");
    }
}

void update_ai() {
    if (ai.y + PADDLE_HEIGHT / 2 < ball.y) {
        ai.y++;
    } else if (ai.y + PADDLE_HEIGHT / 2 > ball.y) {
        ai.y--;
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

void handle_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'w' && player.y > 0) {
            player.y--;
        } else if (c == 's' && player.y + PADDLE_HEIGHT < HEIGHT) {
            player.y++;
        }
    }
}

void update_ball() {
    ball.x += ball_dx;
    ball.y += ball_dy;

    // Ball collision with top and bottom
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball_dy *= -1;
    }

    // Ball collision with paddles
    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ball_dx *= -1;
    }
    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ball_dx *= -1;
    }

    // Ball out of bounds
    if (ball.x < 0 || ball.x >= WIDTH) {
        setup();  // Reset the game
    }
}

int main() {
    setup();
    while (1) {
        handle_input();
        update_ai();
        update_ball();
        draw();
        usleep(100000); // Sleep for 100 ms
    }
    return 0;
}