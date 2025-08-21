//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char screen[HEIGHT][WIDTH];
int paddle_pos = (WIDTH - PADDLE_WIDTH) / 2;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;
bool bricks[BRICK_ROWS][BRICK_COLS];

// Function to setup the game
void setup() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j] = true; // All bricks are initially present
        }
    }
}

// Function to clear the screen
void clear_screen() {
    printf("\033[H\033[J");
}

// Function to render the game
void render() {
    clear_screen();
    
    // Draw top border
    for (int i = 0; i < WIDTH; i++) {
        putchar('#');
    }
    putchar('\n');

    // Draw game area
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1) {
                // Draw paddle
                if (j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH) {
                    putchar('=');
                } else {
                    putchar(' ');
                }
            } else if (bricks[i / 2][j / (WIDTH / BRICK_COLS)] && i < BRICK_ROWS * 2) {
                // Draw bricks
                putchar('*');
            } else if (i == ball_y && j == ball_x) {
                // Draw ball
                putchar('o');
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }

    // Draw bottom border
    for (int i = 0; i < WIDTH; i++) {
        putchar('#');
    }
    putchar('\n');
}

// Function for keyboard input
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

// Function to update the game state
void update() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    }

    // Collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    }

    // Collision with bricks
    if (ball_y < BRICK_ROWS * 2) {
        for (int i = 0; i < BRICK_ROWS; i++) {
            for (int j = 0; j < BRICK_COLS; j++) {
                if (bricks[i][j]) {
                    int brick_x = j * (WIDTH / BRICK_COLS);
                    int brick_y = i * 2;

                    if (ball_x >= brick_x && ball_x < brick_x + (WIDTH / BRICK_COLS) && 
                        ball_y >= brick_y && ball_y < brick_y + 2) {
                        bricks[i][j] = false;
                        ball_dy = -ball_dy;
                    }
                }
            }
        }
    }
}

// Function to control paddle movement
void control() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && paddle_pos > 0) {
            paddle_pos--;
        } else if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) {
            paddle_pos++;
        }
    }
}

// Main game loop
int main() {
    setup();
    while (1) {
        render();
        control();
        update();
        usleep(50000); // Sleep for 50 ms
    }
    return 0;
}