//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 3
#define BRICK_COLUMNS 10

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1; // ball direction
int bricks[BRICK_ROWS][BRICK_COLUMNS];

void init_game() {
    paddle_pos = 16; // Starting position of paddle
    ball_x = 20;
    ball_y = 15;
    
    // Initialize bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            bricks[i][j] = 1; // 1 means brick is present
        }
    }
}

void draw_screen() {
    system("clear"); // Clear terminal screen
    // Draw the screen array
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x < paddle_pos || x >= paddle_pos + PADDLE_WIDTH) {
                if (bricks[y / 2][x / 4] && y < BRICK_ROWS * 2) {
                    printf("#");
                } else if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                    printf("*"); // Wall boundaries
                } else if (x == ball_x && y == ball_y) {
                    printf("O"); // Ball
                } else {
                    printf(" ");
                }
            } else {
                printf("="); // Paddle
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_ball() {
    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Collision with walls
    if (ball_x <= 1 || ball_x >= WIDTH - 2) {
        ball_dx *= -1; // Reverse direction on collision
    }
    if (ball_y <= 0) {
        ball_dy *= -1; // Reverse direction on collision
    }
    // Collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy *= -1; // Bounce back
    }

    // Collision with bricks
    if (ball_y < BRICK_ROWS * 2 && bricks[ball_y / 2][ball_x / 4]) {
        bricks[ball_y / 2][ball_x / 4] = 0; // Remove brick
        ball_dy *= -1; // Bounce back
    }

    // Check if ball falls below the paddle
    if (ball_y >= HEIGHT - 1) {
        printf("Game Over! The ball fell below the paddle.\n");
        exit(0);
    }
}

void move_paddle(int direction) {
    if (direction == -1 && paddle_pos > 1) {
        paddle_pos--;
    } else if (direction == 1 && paddle_pos + PADDLE_WIDTH < WIDTH - 1) {
        paddle_pos++;
    }
}

int main() {
    init_game();

    while (1) {
        draw_screen();
        usleep(300000); // Sleep for a bit to slow down the game

        update_ball();

        // Paddle control
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                move_paddle(-1); // Move left
            } else if (ch == 'd') {
                move_paddle(1); // Move right
            }
        }
    }

    return 0;
}