//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dx, ball_dy;
int bricks[BRICK_ROWS][BRICK_COLS];

void init_game() {
    paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dx = 1;
    ball_dy = -1;

    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            bricks[r][c] = 1; // 1 means brick exists
        }
    }
}

void draw_screen() {
    memset(screen, ' ', sizeof(screen)); // clear screen

    // Draw bricks
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (bricks[r][c]) {
                screen[r][c * 4 + 1] = '#'; // Draw bricks
                screen[r][c * 4 + 2] = '#';
                screen[r][c * 4 + 3] = '#';
            }
        }
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle_pos + i < WIDTH) {
            screen[HEIGHT - 1][paddle_pos + i] = '=';
        }
    }

    // Draw ball
    screen[ball_y][ball_x] = 'O';

    // Print screen
    for (int r = 0; r < HEIGHT; r++) {
        printf("%.*s\n", WIDTH, screen[r]);
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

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

    // Collision detection
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx *= -1; // Hit left or right wall
    }
    if (ball_y <= 0) {
        ball_dy *= -1; // Hit top wall
    } else if (ball_y >= HEIGHT - 1) {
        exit(0); // Missed the paddle
    }

    // Paddle collision
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x <= paddle_pos + PADDLE_WIDTH - 1) {
        ball_dy *= -1; // Ball bounces off paddle
    }

    // Brick collision
    if (ball_y < BRICK_ROWS && bricks[ball_y][ball_x / 4]) {
        bricks[ball_y][ball_x / 4] = 0; // Break the brick
        ball_dy *= -1; // Bounce the ball
    }
}

int main() {
    init_game();

    while (1) {
        draw_screen();

        // User input
        if (kbhit()) {
            char input = getchar();
            if (input == 'a' && paddle_pos > 0) {
                paddle_pos--;
            } else if (input == 'd' && paddle_pos + PADDLE_WIDTH < WIDTH) {
                paddle_pos++;
            } else if (input == 'q') {
                break; // Quit game
            }
        }

        update_ball();
        usleep(100000);
    }

    return 0;
}