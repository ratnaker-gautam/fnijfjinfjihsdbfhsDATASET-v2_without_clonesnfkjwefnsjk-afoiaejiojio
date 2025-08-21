//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init_game(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    player->x = 1;
    player->y = (HEIGHT - PADDLE_HEIGHT) / 2;
    ai->x = WIDTH - 2;
    ai->y = (HEIGHT - PADDLE_HEIGHT) / 2;
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == ball->x && i == ball->y) {
                printf("%c", BALL_CHAR);
            } else if (j == player->x && i >= player->y && i < player->y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else if (j == ai->x && i >= ai->y && i < ai->y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update_ball(Ball *ball, int *ball_dir_x, int *ball_dir_y) {
    ball->x += *ball_dir_x;
    ball->y += *ball_dir_y;

    if(ball->y <= 0 || ball->y >= HEIGHT - 1) { // Bounce off the top/bottom
        *ball_dir_y *= -1;
    }
}

void update_ai(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y--;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }

    // Keep AI paddle within bounds
    if (ai->y < 0) { ai->y = 0; }
    if (ai->y > HEIGHT - PADDLE_HEIGHT) { ai->y = HEIGHT - PADDLE_HEIGHT; }
}

void update_player(Paddle *player) {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && player->y > 0) {
            player->y--;
        }
        if (ch == 's' && player->y < HEIGHT - PADDLE_HEIGHT) {
            player->y++;
        }
    }
}

int main() {
    Ball ball;
    Paddle player, ai;
    int ball_dir_x = 1, ball_dir_y = 1;

    init_game(&ball, &player, &ai);
    
    while (1) {
        draw(&ball, &player, &ai);
        update_ball(&ball, &ball_dir_x, &ball_dir_y);
        update_player(&player);
        update_ai(&ball, &ai);

        // Check for collision with paddles
        if (ball.x == player.x && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ball_dir_x *= -1;
        } else if (ball.x == ai.x && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ball_dir_x *= -1;
        }

        usleep(50000); // Frame rate control
    }

    return 0;
}