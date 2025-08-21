//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 3
#define BRICK_COLUMNS 10

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int exists;
} Brick;

// Function to initialize the terminal settings
void initTerminal() {
    struct termios new_settings;
    
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to reset the terminal settings
void resetTerminal() {
    struct termios new_settings;
    
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to read a character without pressing Enter
int kbhit() {
    struct timeval tv;
    fd_set read_fd;

    FD_ZERO(&read_fd);
    FD_SET(STDIN_FILENO, &read_fd);
    tv.tv_sec = 0;
    tv.tv_usec = 0;

    return select(1, &read_fd, NULL, NULL, &tv);
}

// Draw function to render the game elements
void draw(Ball ball, Paddle paddle, Brick bricks[BRICK_ROWS][BRICK_COLUMNS]) {
    system("clear"); // For Linux terminal clear
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball.y && j == ball.x) {
                printf("O"); // Ball
            } else if (i == HEIGHT - 1 && j >= paddle.x && j < paddle.x + PADDLE_WIDTH) {
                printf("="); // Paddle
            } else {
                int brick_found = 0;
                for (int r = 0; r < BRICK_ROWS; r++) {
                    for (int c = 0; c < BRICK_COLUMNS; c++) {
                        if (bricks[r][c].exists && i == r && j == c) {
                            printf("#"); // Brick
                            brick_found = 1;
                        }
                    }
                }
                if (!brick_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

// Function to update the ball position
void updateBall(Ball *ball, Paddle paddle) {
    ball->x++;
    ball->y++;
    
    // Check for wall collisions
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = ball->x <= 0 ? 1 : WIDTH - 2;
        ball->y++;
    }
    
    // Check for paddle collision
    if (ball->y == HEIGHT - 1 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        ball->y--;
    }
    
    // Check for ground collision
    if (ball->y >= HEIGHT) {
        ball->y = HEIGHT / 2;
        ball->x = WIDTH / 2;
    }
}

// Function to update the bricks
void updateBricks(Ball ball, Brick bricks[BRICK_ROWS][BRICK_COLUMNS]) {
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLUMNS; c++) {
            if (bricks[r][c].exists && ball.y == r && ball.x == c) {
                bricks[r][c].exists = 0; // Remove brick
                ball.y++; // Ball bounces up
            }
        }
    }
}

// Function to move the paddle
void movePaddle(Paddle *paddle, int direction) {
    if (direction == -1 && paddle->x > 0) {
        paddle->x--;
    } else if (direction == 1 && paddle->x < WIDTH - PADDLE_WIDTH) {
        paddle->x++;
    }
}

// Function to initialize game
void initGame(Ball *ball, Paddle *paddle, Brick bricks[BRICK_ROWS][BRICK_COLUMNS]) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    paddle->x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle->y = HEIGHT - 1;
    
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLUMNS; c++) {
            bricks[r][c].exists = 1; // Initialize all bricks
        }
    }
}

int main() {
    Ball ball;
    Paddle paddle;
    Brick bricks[BRICK_ROWS][BRICK_COLUMNS];
    int ch;
    
    initTerminal();
    initGame(&ball, &paddle, bricks);

    while (1) {
        draw(ball, paddle, bricks);
        
        if (kbhit()) {
            ch = getchar();
            if (ch == 'a') {
                movePaddle(&paddle, -1); // move left
            } else if (ch == 'd') {
                movePaddle(&paddle, 1); // move right
            } else if (ch == 'q') {
                break; // Quit game
            }
        }
        
        updateBall(&ball, paddle);
        updateBricks(ball, bricks);
        usleep(50000); // Control game speed
    }

    resetTerminal();
    return 0;
}