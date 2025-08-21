//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define EMPTY_SPACE ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position paddle;
    int score;
} Player;

typedef struct {
    Position ball;
    int dirX, dirY;
} Ball;

void initialize(Player *player, Ball *ball) {
    player->paddle.x = 1;
    player->paddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    player->score = 0;

    ball->ball.x = WIDTH / 2;
    ball->ball.y = HEIGHT / 2;
    ball->dirX = 1;
    ball->dirY = 1;
}

void draw(Player *player, Ball *ball) {
    system("clear");
    
    // Draw Top Border
    for (int i = 0; i <= WIDTH; i++) {
        printf("#");
    }
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) {
                printf("%c", PADDLE_SYMBOL);
                // Draw player paddle
                for (int k = 0; k < PADDLE_HEIGHT; k++) {
                    if (i == player->paddle.y + k) {
                        printf("%-*c", WIDTH - 1, EMPTY_SPACE);
                    }
                }
            } else if (j == ball->ball.x) {
                printf("%c", BALL_SYMBOL);
            } else {
                printf("%c", EMPTY_SPACE);
            }
        }
        printf("#\n");
    }

    // Draw Bottom Border
    for (int i = 0; i <= WIDTH; i++) {
        printf("#");
    }
    printf("\nScore: %d\n", player->score);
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

void update(Player *player, Ball *ball) {
    // Move paddle
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && player->paddle.y > 0) {
            player->paddle.y--;
        } else if (ch == 's' && player->paddle.y < HEIGHT - PADDLE_HEIGHT) {
            player->paddle.y++;
        }
    }

    // Move ball
    ball->ball.x += ball->dirX;
    ball->ball.y += ball->dirY;

    // Check collision with top/bottom walls
    if (ball->ball.y <= 0 || ball->ball.y >= HEIGHT - 1) {
        ball->dirY *= -1;
    }

    // Check collision with left wall (paddle)
    if (ball->ball.x <= 1 && ball->ball.y >= player->paddle.y && ball->ball.y < player->paddle.y + PADDLE_HEIGHT) {
        ball->dirX *= -1;
        player->score++;
    }

    // Reset ball if it goes out of right bounds
    if (ball->ball.x >= WIDTH - 1) {
        ball->ball.x = WIDTH / 2;
        ball->ball.y = HEIGHT / 2;
        ball->dirX *= -1;
        player->score = 0; // Reset score
    }
}

void ai_move(Player *ai, Ball *ball) {
    if (ball->ball.y < ai->paddle.y) {
        if (ai->paddle.y > 0) {
            ai->paddle.y--;
        }
    } else if (ball->ball.y > ai->paddle.y + PADDLE_HEIGHT - 1) {
        if (ai->paddle.y < HEIGHT - PADDLE_HEIGHT) {
            ai->paddle.y++;
        }
    }
}

int main() {
    Player player = {0};
    Player ai = {0};
    Ball ball = {0};

    initialize(&player, &ball);
    ai.paddle.x = WIDTH - 2;  // AI paddle on right

    while (1) {
        draw(&player, &ball);
        update(&player, &ball);
        ai_move(&ai, &ball);
        usleep(100000); // Control game speed
    }

    return 0;
}