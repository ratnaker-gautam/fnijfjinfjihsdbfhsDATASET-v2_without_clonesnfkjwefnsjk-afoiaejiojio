//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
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
int paddle_position;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1; // Ball movement direction
int bricks[BRICK_ROWS][BRICK_COLS];

void initialize_game() {
    // Initialize paddle position
    paddle_position = WIDTH / 2 - PADDLE_WIDTH / 2;

    // Initialize ball position
    ball_x = HEIGHT - 2;
    ball_y = WIDTH / 2;

    // Initialize bricks
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            bricks[r][c] = 1; // All bricks are present
        }
    }
}

void draw_screen() {
    // Clear the screen
    printf("\033[H\033[J");
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            if (r == 0 || r == HEIGHT - 1)
                putchar('-');
            else if (c == paddle_position && r == HEIGHT - 1) 
                putchar('=');
            else if (c == ball_y && r == ball_x)
                putchar('O');
            else if (bricks[r / 4][c / 4])  // Adding some spacing for bricks
                putchar('#');
            else
                putchar(' ');
        }
        putchar('\n');
    }
}

int key_pressed() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void update_ball() {
    ball_x += ball_dy;
    ball_y += ball_dx;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= HEIGHT - 1) {
        ball_dy = -ball_dy;
    }
    if (ball_y <= 0 || ball_y >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }

    // Ball collision with paddle
    if (ball_x == HEIGHT - 2 && ball_y >= paddle_position && ball_y < paddle_position + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    }

    // Ball collision with bricks
    if (ball_x <= HEIGHT - 2) {
        if (bricks[ball_x / 4][ball_y / 4]) {
            bricks[ball_x / 4][ball_y / 4] = 0;
            ball_dy = -ball_dy;
        }
    }
}

int main() {
    initialize_game();

    while (1) {
        draw_screen();

        // Update ball position
        update_ball();

        // Check for user input
        int ch = key_pressed();
        if (ch == 'a' && paddle_position > 0) {
            paddle_position--;
        } else if (ch == 'd' && paddle_position < WIDTH - PADDLE_WIDTH) {
            paddle_position++;
        } else if (ch == 'q') {
            break; // Quit game
        }

        usleep(100000); // Sleep for smooth gameplay
    }

    return 0;
}