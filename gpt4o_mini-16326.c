//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 8

char screen[HEIGHT][WIDTH];
int bricks[BRICK_ROWS][BRICK_COLS] = {0};
int paddle_pos = WIDTH / 2 - 2;
int ball_x = WIDTH / 2, ball_y = HEIGHT - 3;
int ball_dx = 1, ball_dy = -1;
int score = 0;

void init_screen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1) {
                screen[i][j] = ' ';
            } else {
                screen[i][j] = ' ';
            }
        }
    }
}

void init_bricks() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j] = 1; // brick present
        }
    }
}

void draw_screen() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + 4) {
                printf("=");
            } else if (bricks[i / 4][j / 5] && i < HEIGHT - 2 && j % 5 == 0) {
                printf("#");
            } else if (i == ball_y && j == ball_x) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return ch;
}

void update_ball() {
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    }
    if (ball_y >= HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + 4) {
        ball_dy = -ball_dy;
        score++;
    }
    ball_x += ball_dx;
    ball_y += ball_dy;
    
    if (ball_y >= HEIGHT) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
}

void update_bricks() {
    if (ball_y < HEIGHT - 2 && ball_y % 4 == 0) {
        int brick_col = ball_x / 5;
        if (brick_col < BRICK_COLS && bricks[ball_y / 4][brick_col]) {
            bricks[ball_y / 4][brick_col] = 0;
            ball_dy = -ball_dy;
            score += 10;
        }
    }
}

int main() {
    init_screen();
    init_bricks();

    while (1) {
        draw_screen();
        update_ball();
        update_bricks();

        if (kbhit()) {
            int ch = kbhit();
            if (ch == 'a' && paddle_pos > 0) {
                paddle_pos--;
            }
            if (ch == 'd' && paddle_pos < WIDTH - 4) {
                paddle_pos++;
            }
        }
        usleep(100000);
    }

    return 0;
}