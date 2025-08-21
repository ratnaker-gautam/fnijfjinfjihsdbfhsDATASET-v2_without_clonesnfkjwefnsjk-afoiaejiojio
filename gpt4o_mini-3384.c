//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_WIDTH 6
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define MAX_BALLS 3

char screen[HEIGHT][WIDTH + 1]; // Screen buffer for rendering
int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;
int bricks[BRICK_ROWS][BRICK_COLS];
int score = 0;

struct termios original_tio;

// Function to set terminal settings for raw input
void set_raw_mode() {
    struct termios new_tio;
    tcgetattr(STDIN_FILENO, &original_tio);
    new_tio = original_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
}

// Function to reset terminal settings
void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_tio);
}

// Function to render the game on the screen
void render() {
    system("clear"); // Clear screen for Linux
    for (int r = 0; r < HEIGHT; ++r) {
        for (int c = 0; c < WIDTH; ++c) {
            putchar(screen[r][c]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

// Function to initialize the game
void init_game() {
    // Initialize the screen and bricks
    for (int r = 0; r < HEIGHT; ++r) {
        for (int c = 0; c < WIDTH; ++c) {
            screen[r][c] = ' ';
        }
        screen[r][WIDTH] = '\0';
    }

    // Initialize the paddle
    for (int i = 0; i < PADDLE_WIDTH; ++i) {
        screen[HEIGHT - 1][paddle_pos + i] = '=';
    }

    // Initialize the bricks
    for (int r = 0; r < BRICK_ROWS; ++r) {
        for (int c = 0; c < BRICK_COLS; ++c) {
            if ((r + c) % 2 == 0) {
                bricks[r][c] = 1; // Brick present
                screen[r][c * 3 + 1] = '#'; // Representing brick
            } else {
                bricks[r][c] = 0; // No brick
            }
        }
    }

    // Initial ball position
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    screen[ball_y][ball_x] = 'O';
}

// Function to check for key presses
int kbhit() {
    struct termios oldt;
    struct termios newt;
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

    return c;
}

// Function to update game state
void update_game() {
    screen[ball_y][ball_x] = ' '; // Clear ball's old position

    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Collision detection with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx *= -1; // Reverse direction
    }
    if (ball_y <= 0) {
        ball_dy *= -1;
    }
    if (ball_y >= HEIGHT - 1) {
        // Ball fell below the paddle
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }

    // Collision detection with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy *= -1; // Reverse direction
    }

    // Collision detection with bricks
    if (ball_y < BRICK_ROWS && ball_x % 3 == 1 && bricks[ball_y][ball_x / 3]) {
        bricks[ball_y][ball_x / 3] = 0; // Remove brick
        score += 10; // Increase score
        ball_dy *= -1; // Reverse direction
        screen[ball_y][ball_x] = ' '; // Clear brick
    }

    screen[ball_y][ball_x] = 'O'; // Draw ball at new position
}

// Function to control paddle movement
void move_paddle(int direction) {
    // Clear old paddle position
    for (int i = 0; i < PADDLE_WIDTH; ++i) {
        screen[HEIGHT - 1][paddle_pos + i] = ' ';
    }

    // Update paddle position within bounds
    paddle_pos += direction;
    if (paddle_pos < 0) {
        paddle_pos = 0;
    } else if (paddle_pos > WIDTH - PADDLE_WIDTH) {
        paddle_pos = WIDTH - PADDLE_WIDTH;
    }

    // Draw paddle at new position
    for (int i = 0; i < PADDLE_WIDTH; ++i) {
        screen[HEIGHT - 1][paddle_pos + i] = '=';
    }
}

int main() {
    set_raw_mode();
    init_game();

    while (1) {
        render();
        update_game();

        // Handle input
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                move_paddle(-2); // Move left
            } else if (ch == 'd') {
                move_paddle(2); // Move right
            } else if (ch == 'q') {
                break; // Quit game
            }
        }
        usleep(100000); // Control game speed
    }

    reset_terminal();
    return 0;
}