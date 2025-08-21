//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_WIDTH 5
#define BRICK_ROWS 5
#define BRICK_COLS 10

char screen[HEIGHT][WIDTH];
int ball_x, ball_y, paddle_x;
int ball_dx = 1, ball_dy = -1;
int bricks[BRICK_ROWS][BRICK_COLS];

struct termios orig_term_attr;

void init_screen() {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            screen[r][c] = ' ';
        }
    }

    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            bricks[r][c] = 1; // Initialize all bricks to 'active'
        }
    }

    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;
    paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
}

void draw_screen() {
    system("clear");
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            if (r == ball_y && c == ball_x) {
                printf("O"); // Ball
            } else if (r == HEIGHT - 2 && c >= paddle_x && c < paddle_x + PADDLE_WIDTH) {
                printf("="); // Paddle
            } else if (bricks[r / 3][c / 3]) {
                printf("#"); // Bricks
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios new_term_attr;
    int old_flags = fcntl(STDIN_FILENO, F_GETFL);

    tcgetattr(STDIN_FILENO, &new_term_attr);
    new_term_attr.c_lflag &= ~ICANON; // Disable canonical mode
    new_term_attr.c_lflag &= ~ECHO;   // Disable echo
    tcsetattr(STDIN_FILENO, TCSANOW, &new_term_attr);
    fcntl(STDIN_FILENO, F_SETFL, old_flags | O_NONBLOCK);
    
    char c;
    int result = read(STDIN_FILENO, &c, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_term_attr);
    fcntl(STDIN_FILENO, F_SETFL, old_flags);
    
    return result > 0 ? c : 0;
}

void update_game() {
    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Bounce off walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    }

    // Bounce off paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    }

    // Check for brick collisions
    if (ball_y < BRICK_ROWS * 3) {
        int brick_row = ball_y / 3;
        int brick_col = ball_x / 3;
        
        if (bricks[brick_row][brick_col]) {
            bricks[brick_row][brick_col] = 0; // Hit a brick
            ball_dy = -ball_dy;
        }
    }

    // Game over condition
    if (ball_y >= HEIGHT) {
        printf("Game Over!\n");
        exit(0);
    }
}

void cleanup() {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_term_attr);
}

int main() {
    struct termios new_term_attr;
    tcgetattr(STDIN_FILENO, &orig_term_attr);
    atexit(cleanup);

    init_screen();
    while (1) {
        draw_screen();
        update_game();
        int key = kbhit();
        
        if (key == 'a' && paddle_x > 0) {
            paddle_x--;
        } else if (key == 'd' && paddle_x < WIDTH - PADDLE_WIDTH) {
            paddle_x++;
        }
        usleep(100000); // 10 times per second
    }
    return 0;
}