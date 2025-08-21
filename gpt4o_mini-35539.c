//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 3
#define BRICK_COLS 8

char grid[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1; // Ball direction
int score = 0;
int bricks[BRICK_ROWS][BRICK_COLS];

void initialize() {
    // Initialize grid and paddle position
    memset(grid, ' ', sizeof(grid));
    paddle_pos = WIDTH / 2 - 2;

    // Initialize bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j] = 1; // Brick exists
        }
    }

    // Set initial ball position
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
}

void draw() {
    system("clear"); // Clear the terminal
    // Draw the grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + 5) {
                putchar('='); // Paddle
            } else if (bricks[i / 7][j / 5] == 1 && i < 3 * 7) {
                putchar('#'); // Brick
            } else if (i == ball_y && j == ball_x) {
                putchar('o'); // Ball
            } else {
                putchar(' '); // Empty space
            }
        }
        putchar('\n');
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

    // Check for collisions
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx; // Bounce off walls
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Bounce off top
    }
    if (ball_y >= HEIGHT - 1) {
        printf("Game Over! Your score: %d\n", score);
        exit(0); // Game over
    } 
    // Paddle collision
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + 5) {
        ball_dy = -ball_dy; // Bounce off paddle
    }
    // Brick collision
    int brick_row = ball_y / 7;
    int brick_col = ball_x / 5;
    if (brick_row < BRICK_ROWS && bricks[brick_row][brick_col] == 1) {
        bricks[brick_row][brick_col] = 0; // Break the brick
        score += 10;
        ball_dy = -ball_dy; // Bounce off the brick
    }
}

void move_paddle(char direction) {
    // Move paddle left or right
    if (direction == 'a' && paddle_pos > 0) {
        paddle_pos--;
    }
    if (direction == 'd' && paddle_pos < WIDTH - 5) {
        paddle_pos++;
    }
}

int main() {
    char input;
    initialize();

    while (1) {
        draw();
        update_ball();

        if (kbhit()) {
            input = getchar();
            move_paddle(input);
        }

        usleep(100000); // Adjust speed
    }

    return 0;
}