//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 2
#define NUM_BRICKS 8

char screen[HEIGHT][WIDTH];
int paddle_pos = WIDTH / 2 - 2;
int ball_x = WIDTH / 2, ball_y = HEIGHT - 3;
int ball_dx = 1, ball_dy = -1; // Ball movement direction
bool bricks[NUM_BRICKS];

void setup();
void draw();
void input();
void logic();
void reset_bricks();
char getkey();
struct termios oldt, newt;

int main() {
    for (int i = 0; i < NUM_BRICKS; i++) bricks[i] = true; // Initialize bricks
    setup();
    
    while (1) {
        draw();
        input();
        logic();
        usleep(100000); // Sleep for a while to control speed
    }

    return 0;
}

void setup() {
    // Initialize terminal settings for non-buffered input
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    
    reset_bricks();
}

void reset_bricks() {
    for (int i = 0; i < NUM_BRICKS; i++) bricks[i] = true; // Reset bricks
}

void draw() {
    // Clear screen
    printf("\033[H\033[J");

    // Draw bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i]) {
            for (int j = 0; j < BRICK_WIDTH; j++) {
                screen[1 + i / 4][i * BRICK_WIDTH + j] = '#';
            }
        }
    }

    // Draw paddle
    for (int i = 0; i < 5; i++) {
        screen[HEIGHT - 1][paddle_pos + i] = '#';
    }

    // Draw ball
    screen[ball_y][ball_x] = 'O';

    // Display the screen
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            putchar(screen[r][c] ? screen[r][c] : ' ');
        }
        putchar('\n');
    }

    // Reset the screen
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            screen[r][c] = 0;
        }
    }
}

void input() {
    if (getkey() == 'a' && paddle_pos > 0) paddle_pos--;
    if (getkey() == 'd' && paddle_pos < WIDTH - 5) paddle_pos++;
}

void logic() {
    // Move ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for collisions with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) ball_dx = -ball_dx; // Wall collision
    if (ball_y <= 0) ball_dy = -ball_dy; // Ceiling collision

    // Check for collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + 5) {
        ball_dy = -ball_dy;
    }

    // Check for collision with bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i]) {
            int brick_x = i * BRICK_WIDTH;
            int brick_y = 1 + i / 4;
            if (ball_x >= brick_x && ball_x < brick_x + BRICK_WIDTH && ball_y == brick_y) {
                bricks[i] = false; // Hit the brick
                ball_dy = -ball_dy;
            }
        }
    }

    // Ball falls below the paddle
    if (ball_y >= HEIGHT) {
        printf("Game Over\n");
        exit(0); // End game
    }
}

char getkey() {
    int byteswaiting;
    ioctl(0, FIONREAD, &byteswaiting);
    if (byteswaiting > 0) {
        char c;
        read(0, &c, 1);
        return c;
    }
    return 0;
}