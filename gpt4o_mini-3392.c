//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define BRICK_COUNT 6
#define PADDLE_WIDTH 5

char screen[HEIGHT][WIDTH + 1];
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1; // Ball's direction
int paddle_x;
int bricks[BRICK_COUNT][2]; // Each brick has x and y position
int score = 0;

void init_game() {
    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    for (int i = 0; i < BRICK_COUNT; i++) {
        bricks[i][0] = (i * (WIDTH / BRICK_COUNT)) + 1; // x position
        bricks[i][1] = 1; // y position
    }
}

void draw() {
    // Clear screen
    printf("\033[H\033[J");
    
    // Initialize the screen with spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x >= paddle_x && x < paddle_x + PADDLE_WIDTH) {
                screen[y][x] = '=';
            } else if (y == ball_y && x == ball_x) {
                screen[y][x] = 'O';
            } else {
                screen[y][x] = ' ';
                // Draw bricks
                for (int i = 0; i < BRICK_COUNT; i++) {
                    if (bricks[i][1] == y && bricks[i][0] == x) {
                        screen[y][x] = '#';
                    }
                }
            }
        }
        screen[y][WIDTH] = '\0';
        printf("%s\n", screen[y]);
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_game() {
    // Move ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx *= -1; // Reverse direction
    }

    if (ball_y <= 0) {
        ball_dy *= -1; // Reverse direction
    }

    // Check for collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy *= -1;
    }

    // Check for collision with bricks
    for (int i = 0; i < BRICK_COUNT; i++) {
        if (bricks[i][1] == ball_y && bricks[i][0] == ball_x) {
            ball_dy *= -1;
            bricks[i][0] = -1; // Remove brick
            bricks[i][1] = -1; // Setting position out of bounds
            score++;
        }
    }

    // Reset ball if it falls down
    if (ball_y >= HEIGHT) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
}

void move_paddle(int direction) {
    if (direction == -1 && paddle_x > 0) {
        paddle_x--;
    } else if (direction == 1 && paddle_x < WIDTH - PADDLE_WIDTH) {
        paddle_x++;
    }
}

int main() {
    init_game();

    while (1) {
        draw();
        update_game();

        // Handle paddle movement
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                move_paddle(-1); // Move left
            } else if (ch == 'd') {
                move_paddle(1); // Move right
            }
        }

        usleep(100000); // Delay to control speed
    }

    return 0;
}