//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Romeo and Juliet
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

char field[HEIGHT][WIDTH + 1];
int paddle_pos;
int ball_x, ball_y;
int ball_dx, ball_dy;
int bricks[BRICK_ROWS][BRICK_COLS];

struct termios orig_termios;

// Function to initialize terminal settings
void reset_terminal_mode() {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}

void set_conio_terminal_mode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios new_termios = orig_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

// Function to check if a keyboard character is available
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

// Function to initialize the game field
void initialize_game() {
    paddle_pos = (WIDTH / 2) - (PADDLE_WIDTH / 2);
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dx = 1;
    ball_dy = -1;

    for (int i = 0; i < BRICK_ROWS; ++i) {
        for (int j = 0; j < BRICK_COLS; ++j) {
            bricks[i][j] = 1; // All bricks are alive
        }
    }
    memset(field, ' ', sizeof(field));
    for (int i = 0; i < HEIGHT; ++i) {
        field[i][WIDTH] = '\0'; // Null-terminate each row
    }
}

// Function to draw the game state
void draw_game() {
    system("clear");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Draw bricks
            if (bricks[i / 4][j / 4] == 1 && i % 4 == 0) {  // Position bricks
                putchar('X');
            } else if (i == ball_y && j == ball_x) { // Ball
                putchar('O');
            } else if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH) { // Paddle
                putchar('=');
            } else {
                putchar(field[i][j]);
            }
        }
        putchar('\n');
    }
}

// Function to update game state
int update_game() {
    // Ball movement
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for wall collisions
    if (ball_x <= 0 || ball_x >= WIDTH - 1) ball_dx *= -1;
    if (ball_y <= 0) ball_dy *= -1;

    // Check for paddle collision
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy *= -1;
    }

    // Check for brick collision
    if (ball_y < HEIGHT - 1 && bricks[ball_y / 4][ball_x / 4] == 1) {
        ball_dy *= -1;
        bricks[ball_y / 4][ball_x / 4] = 0; // Brick destroyed
    }

    // Check for game over condition
    if (ball_y >= HEIGHT) return 0; // Game over

    return 1; // Continue the game
}

// Main function
int main() {
    set_conio_terminal_mode();
    atexit(reset_terminal_mode);
    srand(time(NULL));

    initialize_game();

    while (1) {
        draw_game();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && paddle_pos > 0) paddle_pos--;
            if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) paddle_pos++;
        }
        if (!update_game()) {
            printf("Alas! The game hath ended!\n");
            break;
        }
        usleep(100000); // Wait for a while
    }

    return 0;
}