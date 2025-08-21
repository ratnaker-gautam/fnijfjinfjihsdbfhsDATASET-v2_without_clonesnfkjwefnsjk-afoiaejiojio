//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define BOARD_WIDTH 40
#define BOARD_HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_COUNT 24
#define MAX_LIVES 3

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    bool active;
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[BRICK_COUNT];
int lives = MAX_LIVES;
bool game_over = false;

// Function to initialize the game
void init_game() {
    ball.x = BOARD_WIDTH / 2;
    ball.y = BOARD_HEIGHT - 3;
    paddle.x = (BOARD_WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = BOARD_HEIGHT - 1;

    for (int i = 0; i < BRICK_COUNT; i++) {
        bricks[i].x = (i % 8) * 5 + 1;
        bricks[i].y = (i / 8) + 1;
        bricks[i].active = true;
    }
}

// Function to draw the board
void draw_board() {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (i == 0 || i == BOARD_HEIGHT - 1) {
                printf("#"); // Border
            } else if (j == ball.x && i == ball.y) {
                printf("O"); // Ball
            } else if (j >= paddle.x && j < paddle.x + PADDLE_WIDTH && i == paddle.y) {
                printf("="); // Paddle
            } else {
                bool brick_found = false;
                for (int b = 0; b < BRICK_COUNT; b++) {
                    if (bricks[b].active && bricks[b].x == j && bricks[b].y == i) {
                        printf("*"); // Brick
                        brick_found = true;
                        break;
                    }
                }
                if (!brick_found) {
                    printf(" "); // Empty space
                }
            }
        }
        printf("\n");
    }
    printf("Lives: %d\n", lives);
}

// Function to check for keyboard input
int kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int result = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return result;
}

// Function to update the game state
void update_game() {
    ball.y -= 1; // Move ball up

    // Ball collision with paddle
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.y -= 1; // Bounce ball back
    }

    // Ball collision with bricks
    for (int i = 0; i < BRICK_COUNT; i++) {
        if (bricks[i].active && bricks[i].x == ball.x && bricks[i].y == ball.y) {
            bricks[i].active = false;
            ball.y -= 1; // Bounce ball back
        }
    }

    // Ball collision with walls
    if (ball.x <= 0 || ball.x >= BOARD_WIDTH - 1) {
        ball.x = ball.x <= 0 ? 1 : BOARD_WIDTH - 2; // Bounce ball back
    }

    if (ball.y <= 0) {
        ball.y = 1; // Bounce ball back
    }

    // Ball falls below paddle
    if (ball.y >= BOARD_HEIGHT) {
        lives--;
        if (lives < 1) {
            game_over = true;
        }
        ball.x = BOARD_WIDTH / 2; 
        ball.y = BOARD_HEIGHT - 3; // Reset ball
    }
}

// Function to control paddle movement
void control_paddle() {
    int input = kbhit();
    if (input != EOF) {
        if (input == 'a' && paddle.x > 1) {
            paddle.x--;
        }
        else if (input == 'd' && paddle.x < BOARD_WIDTH - PADDLE_WIDTH - 1) {
            paddle.x++;
        }
    }
}

// Main function
int main() {
    init_game();
    while (!game_over) {
        draw_board();
        control_paddle();
        update_game();
        usleep(100000); // Adjust game speed
    }
    printf("Game Over!\n");
    return 0;
}