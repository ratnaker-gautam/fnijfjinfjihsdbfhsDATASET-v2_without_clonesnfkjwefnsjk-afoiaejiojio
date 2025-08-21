//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1
#define AI_SPEED 1
#define MS_PER_FRAME 50

char paddle1[PADDLE_HEIGHT], paddle2[PADDLE_HEIGHT];
int ball_x, ball_y, ball_dx, ball_dy;
int player_y, ai_y;
int score1 = 0, score2 = 0;

void setup() {
    for (int i = 0; i < PADDLE_HEIGHT; ++i) {
        paddle1[i] = '#';
        paddle2[i] = '#';
    }
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = BALL_SPEED;
    ball_dy = BALL_SPEED;
    player_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (j == 0 && (i >= player_y && i < player_y + PADDLE_HEIGHT)) {
                putchar(paddle1[i - player_y]);
            } else if (j == WIDTH - 1 && (i >= ai_y && i < ai_y + PADDLE_HEIGHT)) {
                putchar(paddle2[i - ai_y]);
            } else if (i == ball_y && j == ball_x) {
                putchar('O');
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
    printf("Score: Player %d - AI %d\n", score1, score2);
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void update_paddles() {
    int key = kbhit();
    if (key == 'w' && player_y > 0) player_y--;
    if (key == 's' && player_y < HEIGHT - PADDLE_HEIGHT) player_y++;
}

void ai_move() {
    if (ball_y < ai_y) ai_y -= AI_SPEED;
    if (ball_y > ai_y + PADDLE_HEIGHT - 1) ai_y += AI_SPEED;

    if (ai_y < 0) ai_y = 0;
    if (ai_y > HEIGHT - PADDLE_HEIGHT) ai_y = HEIGHT - PADDLE_HEIGHT;
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_y <= 0 || ball_y >= HEIGHT - 1) ball_dy = -ball_dy;

    if (ball_x == 0 && ball_y >= player_y && ball_y < player_y + PADDLE_HEIGHT) {
        ball_dx = -ball_dx;
    }
    if (ball_x == WIDTH - 1 && ball_y >= ai_y && ball_y < ai_y + PADDLE_HEIGHT) {
        ball_dx = -ball_dx;
    }
    if (ball_x < 0) {
        score2++;
        ball_x = WIDTH / 2;
        ball_y = HEIGHT / 2;
    }
    if (ball_x > WIDTH) {
        score1++;
        ball_x = WIDTH / 2;
        ball_y = HEIGHT / 2;
    }
}

int main() {
    setup();
    while (1) {
        draw();
        update_paddles();
        ai_move();
        update_ball();
        usleep(MS_PER_FRAME * 1000);
    }
    return 0;
}