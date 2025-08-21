//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_SPEED_X 1
#define BALL_SPEED_Y -1
#define BRICK_ROWS 3
#define BRICK_COLS (WIDTH / 4)

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dx = BALL_SPEED_X, ball_dy = BALL_SPEED_Y;
int bricks[BRICK_ROWS][BRICK_COLS];

struct termios orig_termios;

// Function to get keyboard input without waiting for Enter key
int kbhit() {
    struct termios new_termios;
    int old_flags;

    tcgetattr(0, &orig_termios);
    new_termios = orig_termios;
    
    new_termios.c_lflag &= ~(ICANON | ECHO);
    
    tcsetattr(0, TCSAFLUSH, &new_termios);
    old_flags = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, old_flags | O_NONBLOCK);

    int c = getchar();

    tcsetattr(0, TCSAFLUSH, &orig_termios);
    fcntl(0, F_SETFL, old_flags);
    
    if (c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

// Function to clear the screen
void clear_screen() {
    printf("\033[H\033[J");
}

// Function to draw the game screen
void draw_screen() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (screen[y][x] == '#') {
                printf("\033[31m#\033[0m"); // Brick in red color
            } else if (screen[y][x] == 'O') {
                printf("\033[32mO\033[0m"); // Ball in green color
            } else if (screen[y][x] == '-') {
                printf("\033[34m-\033[0m"); // Paddle in blue color
            } else {
                putchar(' '); // Empty space
            }
        }
        putchar('\n');
    }
}

// Function to initialize the game
void init_game() {
    paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    for (int y = 0; y < BRICK_ROWS; y++) {
        for (int x = 0; x < BRICK_COLS; x++) {
            bricks[y][x] = 1; // 1 means brick exists
        }
    }
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y < BRICK_ROWS && x % 4 == 0) {
                if (bricks[y][x / 4]) {
                    screen[y][x] = '#'; // Draw bricks
                }
            } else if (y == HEIGHT - 1) {
                for (int p = 0; p < PADDLE_WIDTH; p++) {
                    if (paddle_pos + p < WIDTH) {
                        screen[y][paddle_pos + p] = '-'; // Draw paddle
                    }
                }
            } else {
                screen[y][x] = ' '; // Empty space
            }
        }
    }
    screen[ball_y][ball_x] = 'O'; // Draw ball
}

// Function to update ball position
void update_ball() {
    screen[ball_y][ball_x] = ' '; // Clear ball's previous position

    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx; // Bounce off side walls
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Bounce off the top wall
    }
    
    // Check for collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy = -ball_dy; // Bounce off paddle
    }
    
    // Check for collision with bricks
    if (ball_y < BRICK_ROWS && bricks[ball_y][ball_x / 4]) {
        bricks[ball_y][ball_x / 4] = 0; // Remove brick
        ball_dy = -ball_dy; // Bounce back
    }

    // Check for losing condition
    if (ball_y >= HEIGHT) {
        printf("Game Over! You lost!\n");
        exit(0);
    }

    // Draw ball in new position
    screen[ball_y][ball_x] = 'O'; 
}

// Function to move paddle left or right
void move_paddle(int direction) {
    screen[HEIGHT - 1][paddle_pos] = ' '; // Clear last position of paddle
    screen[HEIGHT - 1][paddle_pos + PADDLE_WIDTH - 1] = ' '; // Clear last position of paddle

    paddle_pos += direction;

    // Keep within screen bounds
    if (paddle_pos < 0) {
        paddle_pos = 0;
    }
    if (paddle_pos > WIDTH - PADDLE_WIDTH) {
        paddle_pos = WIDTH - PADDLE_WIDTH;
    }

    // Draw paddle in new position
    for (int p = 0; p < PADDLE_WIDTH; p++) {
        if (paddle_pos + p < WIDTH) {
            screen[HEIGHT - 1][paddle_pos + p] = '-'; // Draw paddle
        }
    }
}

int main() {
    init_game();
    while (1) {
        draw_screen();
        usleep(30000); // Control game speed

        // Check for user input
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                move_paddle(-1);  // Move left
            } else if (ch == 'd') {
                move_paddle(1);   // Move right
            }
        }

        update_ball(); // Update the ball position
    }

    return 0;
}