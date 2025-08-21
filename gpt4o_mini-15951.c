//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4

typedef struct {
    int x, y;
    int dy; // movement in the y direction
} Paddle;

typedef struct {
    int x, y;
    int dx, dy; // movement in x and y direction
} Ball;

void setup(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = 1; // ball direction
    ball->dy = 1; // ball direction
}

void draw(Paddle *player, Paddle *ai, Ball *ball) {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player->x && y >= player->y && y < player->y + PADDLE_HEIGHT) {
                printf("|");
            } else if (x == ai->x && y >= ai->y && y < ai->y + PADDLE_HEIGHT) {
                printf("|");
            } else if (x == ball->x && y == ball->y) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Paddle Positions: Player %d | AI %d\n", player->y, ai->y);
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dy *= -1; // bounce off top and bottom
    }

    // Check for collision with paddles
    if (ball->x == player->x && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        ball->dx *= -1;
    } else if (ball->x == ai->x && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        ball->dx *= -1;
    }

    // Reset ball if it goes out of bounds
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dx *= -1; // switch direction
    }
}

void update_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        ai->y--;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }
    // Ensure AI paddle stays within bounds
    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - PADDLE_HEIGHT) ai->y = HEIGHT - PADDLE_HEIGHT;
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int rv;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    rv = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (rv > 0) ? ch : 0;
}

void move_player(Paddle *player) {
    int input = kbhit();
    if (input == 'w' && player->y > 0) {
        player->y--;
    } else if (input == 's' && player->y < HEIGHT - PADDLE_HEIGHT) {
        player->y++;
    }
}

int main() {
    Paddle player, ai;
    Ball ball;
    setup(&player, &ai, &ball);

    while (true) {
        move_player(&player);
        update_ball(&ball, &player, &ai);
        update_ai(&ai, &ball);
        draw(&player, &ai, &ball);
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}