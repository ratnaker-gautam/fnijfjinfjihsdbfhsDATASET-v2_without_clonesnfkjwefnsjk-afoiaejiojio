//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'

typedef struct {
    int x, y;
    int dy; // moving direction
} Ball;

typedef struct {
    int x, y; // Paddle's top left position
} Paddle;

Ball ball;
Paddle player, ai;

void init() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dy = 1;

    player.x = 1;
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) putchar('#');
    putchar('\n');

    for (int i = 0; i < HEIGHT; i++) {
        putchar('#');
        for (int j = 0; j < WIDTH; j++) {
            if (j == ball.x && i == ball.y) {
                putchar(BALL_SYMBOL);
            } else if (j == player.x && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                putchar(PADDLE_SYMBOL);
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                putchar(PADDLE_SYMBOL);
            } else {
                putchar(' ');
            }
        }
        putchar('#');
        putchar('\n');
    }
    
    for (int i = 0; i < WIDTH + 2; i++) putchar('#');
    putchar('\n');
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

void update_ai() {
    if (ball.y < ai.y) {
        ai.y--;
    } else if (ball.y > ai.y + PADDLE_HEIGHT - 1) {
        ai.y++;
    }
}

void update_ball() {
    ball.x += 1;

    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dy *= -1;
    }

    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ball.x = player.x + 1;
        ball.dy = (ball.dy == 1) ? 1 : -1;
    }

    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ball.x = ai.x - 1;
        ball.dy = (ball.dy == 1) ? 1 : -1;
    }

    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        // Reset ball to center
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
    }
}

void move_player(char direction) {
    if (direction == 'w' && player.y > 0) {
        player.y--;
    } else if (direction == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
        player.y++;
    }
}

int main() {
    char input;
    init();

    while (1) {
        draw();
        update_ai();
        update_ball();

        if (kbhit()) {
            input = getchar();
            if (input == 'q') break;
            move_player(input);
        }
        usleep(100000);
    }

    return 0;
}