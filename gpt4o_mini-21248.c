//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 3
#define BALL 'O'
#define PADDLE '='
#define EMPTY ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void setup(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    player->x = 1;
    player->y = HEIGHT / 2 - 1;
    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2 - 1;
}

void draw(Ball ball, Paddle player, Paddle ai) {
    system("clear");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == ball.x && i == ball.y) {
                putchar(BALL);
            } else if ((j >= player.x && j < player.x + PADDLE_WIDTH) && (i >= player.y && i < player.y + PADDLE_WIDTH)) {
                putchar(PADDLE);
            } else if ((j >= ai.x && j < ai.x + PADDLE_WIDTH) && (i >= ai.y && i < ai.y + PADDLE_WIDTH)) {
                putchar(PADDLE);
            } else {
                putchar(EMPTY);
            }
        }
        putchar('\n');
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int pos;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    pos = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return pos;
}

void update_ball(Ball *ball, Paddle player, Paddle ai, int *ball_direction_x, int *ball_direction_y) {
    ball->x += *ball_direction_x;
    ball->y += *ball_direction_y;

    // Bounce off top and bottom walls
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        *ball_direction_y = -(*ball_direction_y);
    }

    // Bounce off paddles
    if (ball->x == player.x + PADDLE_WIDTH && ball->y >= player.y && ball->y < player.y + PADDLE_WIDTH) {
        *ball_direction_x = -(*ball_direction_x);
    }
    if (ball->x == ai.x - 1 && ball->y >= ai.y && ball->y < ai.y + PADDLE_WIDTH) {
        *ball_direction_x = -(*ball_direction_x);
    }

    // Reset ball if it goes out of bounds
    if (ball->x < 0 || ball->x >= WIDTH) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void update_ai(Ball ball, Paddle *ai) {
    if (ball.y < ai->y) {
        ai->y -= (ai->y > 0) ? 1 : 0;
    } else if (ball.y >= ai->y + PADDLE_WIDTH) {
        ai->y += (ai->y < HEIGHT - PADDLE_WIDTH) ? 1 : 0;
    }
}

int main() {
    Ball ball;
    Paddle player, ai;
    int ball_direction_x = 1, ball_direction_y = 1;

    setup(&ball, &player, &ai);

    while (1) {
        draw(ball, player, ai);

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'q') break;
            if (ch == 'w' && player.y > 0) player.y--;
            if (ch == 's' && player.y < HEIGHT - PADDLE_WIDTH) player.y++;
        }

        update_ball(&ball, player, ai, &ball_direction_x, &ball_direction_y);
        update_ai(ball, &ai);
        usleep(100000);
    }

    return 0;
}