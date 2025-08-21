//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 50
#define HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define PADDLE_WIDTH 7

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dir_x, ball_dir_y;

void setup() {
    paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dir_x = 1;
    ball_dir_y = -1;
    
    // Initialize the screen with spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Create bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (i * 5 + j < BRICK_ROWS * BRICK_COLS) {
                screen[i + 1][j * 5 + 1] = '#';
                screen[i + 1][j * 5 + 2] = '#';
                screen[i + 1][j * 5 + 3] = '#';
            }
        }
    }
}

void draw() {
    system("clear");
    screen[HEIGHT - 1][paddle_pos] = '=';
    screen[HEIGHT - 1][paddle_pos + 1] = '=';
    screen[HEIGHT - 1][paddle_pos + 2] = '=';
    screen[HEIGHT - 1][paddle_pos + 3] = '=';
    screen[HEIGHT - 1][paddle_pos + 4] = '=';
    screen[HEIGHT - 1][paddle_pos + 5] = '=';
    screen[HEIGHT - 1][paddle_pos + 6] = '=';

    // Draw the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
    putchar('\n');
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char c;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    if (read(STDIN_FILENO, &c, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return c;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void update() {
    // Move the ball
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x *= -1; // Change direction on x-axis
    }
    if (ball_y <= 0) {
        ball_dir_y *= -1; // Change direction on y-axis
    }

    // Ball collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dir_y *= -1; // Change direction on y-axis
    }

    // Ball falling off the screen
    if (ball_y >= HEIGHT) {
        printf("Game Over! You let the ball fall!\n");
        exit(0);
    }

    // Reset paddle position
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        screen[HEIGHT - 1][paddle_pos + i] = ' ';
    }
}

void handle_input() {
    int ch = kbhit();
    if (ch == 27) {    // Escape key
        exit(0);
    } else if (ch == 'a' && paddle_pos > 0) {
        paddle_pos--;
    } else if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) {
        paddle_pos++;
    }
}

int main() {
    setup();
    while (1) {
        handle_input();
        update();
        draw();
        usleep(100000); // Sleep for a brief moment
    }
    return 0;
}