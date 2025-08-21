//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: random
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
int paddle_pos;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;
int bricks[BRICK_ROWS][BRICK_COLS];

void init_game() {
    paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;

    // Initialize bricks
    for(int i = 0; i < BRICK_ROWS; i++) {
        for(int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j] = 1; // 1 means brick exists
        }
    }
}

void draw() {
    // Clear screen
    printf("\033[H\033[J");

    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH) {
                printf("=");
            } else if (i == ball_y && j == ball_x) {
                printf("O");
            } else if (bricks[i / 4][j / 4] && (i % 4 == 0) && (j % 4 == 0)) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Controls: A (left), D (right), Q (quit)\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void handle_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle_pos > 0) {
            paddle_pos--;
        } else if (c == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) {
            paddle_pos++;
        } else if (c == 'q') {
            exit(0);
        }
    }
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for wall collisions
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    }
    
    // Check paddle collision
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    }

    // Check brick collision
    if (ball_y >= 0 && ball_y < HEIGHT - 2 && ball_x >= 0 && ball_x < WIDTH) {
        if (bricks[ball_y / 4][ball_x / 4]) {
            bricks[ball_y / 4][ball_x / 4] = 0;
            ball_dy = -ball_dy;
        }
    }

    // Check for game over
    if (ball_y >= HEIGHT) {
        printf("Game Over! You missed the ball!\n");
        exit(0);
    }
}

int main() {
    init_game();
    while (1) {
        draw();
        handle_input();
        update_ball();
        usleep(100000); // Sleep for a while to slow down the game
    }
    return 0;
}