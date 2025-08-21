//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 1
#define MAX_BRICKS 50

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1; // Ball direction
int bricks[MAX_BRICKS][2]; // Brick positions
int brick_count = 0;

// Function to set terminal to raw mode
void enableRawMode() {
    struct termios raw;
    tcgetattr(0, &raw);
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSAFLUSH, &raw);
}

// Function to read a keyboard character (non-blocking)
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    int ch;
    int oldflag = 0;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

// Function to initialize the screen
void initScreen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
    paddle_pos = (WIDTH / 2) - (PADDLE_WIDTH / 2);
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;
    
    // Initialize bricks
    for (int y = 1; y < 5; y++) {
        for (int x = 0; x < WIDTH; x += BRICK_WIDTH + 1) {
            if (brick_count < MAX_BRICKS) {
                bricks[brick_count][0] = x;
                bricks[brick_count][1] = y;
                brick_count++;
            }
        }
    }
}

// Function to draw the screen
void drawScreen() {
    initScreen();
    // Draw bricks
    for (int i = 0; i < brick_count; i++) {
        int x = bricks[i][0];
        int y = bricks[i][1];
        if (i < MAX_BRICKS) {
            for (int j = 0; j < BRICK_WIDTH && (x + j) < WIDTH; j++) {
                screen[y][x + j] = '#';
            }
        }
    }
    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        screen[HEIGHT - 1][paddle_pos + i] = '-';
    }
    // Draw ball
    screen[ball_y][ball_x] = 'O';

    // Print the screen
    system("clear"); // Clear the terminal screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

// Function to update the game state
void updateGame() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Bounce off the walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    }

    // Paddle collision detection
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    }

    // Brick collision detection
    for (int i = 0; i < brick_count; i++) {
        if (bricks[i][0] != -1 && ball_y == bricks[i][1]) {
            if (ball_x >= bricks[i][0] && ball_x < bricks[i][0] + BRICK_WIDTH) {
                ball_dy = -ball_dy;
                bricks[i][0] = -1; // Mark brick as destroyed
                break;
            }
        }
    }

    // Game over condition
    if (ball_y >= HEIGHT) {
        printf("Game Over! You lost!\n");
        exit(0);
    }
}

// Main game loop
int main() {
    enableRawMode();
    initScreen();

    while (1) {
        drawScreen();

        if (kbhit()) {
            int ch = getchar();
            if (ch == 'a' && paddle_pos > 0) {
                paddle_pos--;
            } else if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) {
                paddle_pos++;
            }
        }

        updateGame();
        usleep(100000); // Sleep for 100 ms
    }

    return 0;
}