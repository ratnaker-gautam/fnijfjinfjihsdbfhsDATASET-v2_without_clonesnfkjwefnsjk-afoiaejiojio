//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PADDLE_HEIGHT 3

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int y; // Top position of paddle
} Paddle;

void setup(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    system("clear");  // ANSI escape code to clear the screen

    // Draw top border
    for (int i = 0; i <= WIDTH + 1; i++) printf("#");
    printf("\n");

    // Draw play area
    for (int h = 0; h < HEIGHT; h++) {
        printf("#");
        for (int w = 0; w < WIDTH; w++) {
            if (w == 0 && h >= player->y && h < player->y + PADDLE_HEIGHT) {
                printf(" | ");  // Player paddle
            } else if (w == WIDTH - 1 && h >= ai->y && h < ai->y + PADDLE_HEIGHT) {
                printf(" | ");  // AI paddle
            } else if (w == ball->x && h == ball->y) {
                printf("o");  // Ball
            } else {
                printf(" ");
            }
        }
        printf("#\n");
    }

    // Draw bottom border
    for (int i = 0; i <= WIDTH + 1; i++) printf("#");
    printf("\n");
}

int kbhit() {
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

    if (res == -1) return 0;

    return ch;
}

void update(Ball *ball, Paddle *player, Paddle *ai, int *ballDirX, int *ballDirY) {
    // Move ball
    ball->x += *ballDirX;
    ball->y += *ballDirY;

    // Ball collision with top and bottom
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        *ballDirY = -(*ballDirY);
    }

    // Collision with paddles
    if (ball->x <= 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        *ballDirX = -(*ballDirX);
    } else if (ball->x >= WIDTH - 2 && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        *ballDirX = -(*ballDirX);
    }

    // AI paddle movement
    if (ball->y < ai->y) {
        ai->y--;
    } else if (ball->y >= ai->y + PADDLE_HEIGHT) {
        ai->y++;
    }

    // Prevent AI paddle from going out of bounds
    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - PADDLE_HEIGHT) ai->y = HEIGHT - PADDLE_HEIGHT;
}

int main() {
    Ball ball;
    Paddle player, ai;
    int ballDirX = 1; // Ball direction X
    int ballDirY = 1; // Ball direction Y

    setup(&ball, &player, &ai);

    while (1) {
        draw(&ball, &player, &ai);
        update(&ball, &player, &ai, &ballDirX, &ballDirY);

        // Player controls
        char ch = kbhit();
        if (ch == 'w' && player.y > 0) {
            player.y--;
        } else if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
            player.y++;
        } else if (ch == 'q') {
            break; // Quit
        }

        usleep(100000); // Delay for 100ms
    }

    return 0;
}