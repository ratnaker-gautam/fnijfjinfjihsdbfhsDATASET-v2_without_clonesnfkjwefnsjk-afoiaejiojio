//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_BLOCKS 10
#define PADDLE_WIDTH 8

typedef struct {
    int x, y, dx, dy;
} Ball;

typedef struct {
    int x, y;
} Block;

char screen[HEIGHT][WIDTH + 1];
Block blocks[NUM_BLOCKS];
Ball ball;
int paddleX;

void initialize();
void draw();
void update();
void get_input();
int kbhit(void);
void delay(int milliseconds);

int main() {
    initialize();

    while (1) {
        get_input();
        update();
        draw();
        delay(100);
        
        // Check collision with blocks
        for (int i = 0; i < NUM_BLOCKS; ++i) {
            if (blocks[i].x != -1 && ball.x >= blocks[i].x && ball.x < blocks[i].x + 4 && ball.y >= blocks[i].y && ball.y < blocks[i].y + 1) {
                blocks[i].x = -1; // "eat" the block
                ball.dy = -ball.dy; // Change ball direction
            }
        }

        // Game over conditions
        if (ball.y >= HEIGHT) {
            printf("Game Over! The raccoon is still hungry!\n");
            break;
        }
    }

    return 0;
}

void initialize() {
    memset(screen, ' ', sizeof(screen));
    screen[HEIGHT - 1][WIDTH] = '\0';

    paddleX = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;
    ball.dx = 1;
    ball.dy = -1;

    // Create blocks like a hungry raccoon trying to "eat" them
    for (int i = 0; i < NUM_BLOCKS; ++i) {
        blocks[i].x = (i % (WIDTH / 4)) * 4;
        blocks[i].y = i / (WIDTH / 4);
    }
}

void draw() {
    printf("\033[H\033[J"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball.y && j == ball.x) {
                putchar('O'); // The raccoon's snack - a lid!
            } else if (i == HEIGHT - 1 && j >= paddleX && j < paddleX + PADDLE_WIDTH) {
                putchar('_'); // The raccoon's paddle
            } else {
                int block_found = 0;
                for (int k = 0; k < NUM_BLOCKS; k++) {
                    if (blocks[k].x != -1 && i == blocks[k].y && j >= blocks[k].x && j < blocks[k].x + 4) {
                        putchar('#'); // The trash can lid - yummy!
                        block_found = 1;
                        break;
                    }
                }
                if (!block_found) {
                    putchar(screen[i][j]);
                }
            }
        }
        putchar('\n');
    }
}

void update() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Ball hit the walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dx = -ball.dx;
    }
    // Ball hit the paddle
    if (ball.y == HEIGHT - 2 && ball.x >= paddleX && ball.x < paddleX + PADDLE_WIDTH) {
        ball.dy = -ball.dy;
    }
}

void get_input() {
    // Check if a key is pressed
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddleX > 0) {
            paddleX -= 2; // Move left
        } else if (c == 'd' && paddleX < WIDTH - PADDLE_WIDTH) {
            paddleX += 2; // Move right
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void delay(int milliseconds) {
    usleep(milliseconds * 1000);
}