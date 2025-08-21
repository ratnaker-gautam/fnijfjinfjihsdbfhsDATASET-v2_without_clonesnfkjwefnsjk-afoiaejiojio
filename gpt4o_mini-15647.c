//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 3
#define BRICK_COLS 10

char arena[HEIGHT][WIDTH];
int paddle_x;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;
int bricks[BRICK_ROWS][BRICK_COLS];
int score = 0;
int lives = 3;

void init_arena() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == HEIGHT - 1) {
                if (j >= paddle_x && j < paddle_x + PADDLE_WIDTH)
                    arena[i][j] = '=';
                else
                    arena[i][j] = ' ';
            } else {
                arena[i][j] = ' ';
            }
        }
    }
}

void init_bricks() {
    for (int i = 0; i < BRICK_ROWS; ++i) {
        for (int j = 0; j < BRICK_COLS; ++j) {
            bricks[i][j] = 1; // All bricks are present
        }
    }
}

void draw_arena() {
    system("clear");
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (bricks[i / 2][j / 4]) {
                arena[i][j] = '#'; // Draw bricks
            }
            putchar(arena[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d    Lives: %d\n", score, lives);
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

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    } else if (ball_y >= HEIGHT - 1) {
        if (ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
            ball_dy = -ball_dy;
        } else {
            lives--;
            if (lives < 0) {
                printf("Game Over!\n");
                exit(0);
            }
            ball_x = WIDTH / 2;
            ball_y = HEIGHT - 2;
            ball_dx = 1;
            ball_dy = -1;
        }
    }

    // Check for brick collision
    if (ball_y < BRICK_ROWS * 2 && bricks[ball_y / 2][ball_x / 4]) {
        bricks[ball_y / 2][ball_x / 4] = 0; // Remove brick
        ball_dy = -ball_dy;
        score += 10;
    }
}

int main() {
    paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    init_arena();
    init_bricks();

    while (1) {
        draw_arena();
        update_ball();

        if (kbhit()) {
            char c = getchar();
            if (c == 'a') {
                paddle_x = (paddle_x > 0) ? paddle_x - 1 : paddle_x;
            } else if (c == 'd') {
                paddle_x = (paddle_x < WIDTH - PADDLE_WIDTH) ? paddle_x + 1 : paddle_x;
            }
        }

        usleep(100000);
    }

    return 0;
}