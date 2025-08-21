//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 3
#define BRICK_COLS 10
#define BRICK_WIDTH 4
#define PADDLE_WIDTH 8

char screen[HEIGHT][WIDTH + 1];
int paddle_x = (WIDTH / 2) - (PADDLE_WIDTH / 2);
int ball_x = WIDTH / 2;
int ball_y = HEIGHT - 2;
int ball_dx = 1;
int ball_dy = -1;
int bricks[BRICK_ROWS][BRICK_COLS] = { {1,1,1,1,1,1,1,1,1,1},
                                         {1,1,1,1,1,1,1,1,1,1},
                                         {1,1,1,1,1,1,1,1,1,1} };

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_screen() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (bricks[y / 7][x / 4] == 1 && y < BRICK_ROWS * 7) {
                screen[y][x] = '#'; 
            } else if (y == ball_y && x == ball_x) {
                screen[y][x] = 'O';
            } else if (y == HEIGHT - 1 && x >= paddle_x && x < paddle_x + PADDLE_WIDTH) {
                screen[y][x] = '=';
            } else {
                screen[y][x] = ' ';
            }
        }
        screen[y][WIDTH] = '\0';
        printf("%s\n", screen[y]);
    }
}

int kbhit() {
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

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Bounce off walls
    if (ball_x <= 0 || ball_x >= WIDTH-1) ball_dx *= -1;
    if (ball_y <= 0) ball_dy *= -1;

    // Check for paddle collision
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy *= -1;
    }

    // Check for brick collision
    if (ball_y < BRICK_ROWS * 7) {
        int brick_row = ball_y / 7;
        int brick_col = ball_x / 4;
        if (bricks[brick_row][brick_col] == 1) {
            bricks[brick_row][brick_col] = 0; // Remove brick
            ball_dy *= -1; // Bounce the ball
        }
    }

    // Check for game over
    if (ball_y >= HEIGHT) {
        printf("Game Over! You lost.\n");
        exit(0);
    }
}

void process_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle_x > 0) paddle_x--; // Move left
        else if (c == 'd' && paddle_x < WIDTH - PADDLE_WIDTH) paddle_x++; // Move right
        else if (c == 'q') exit(0); // Quit
    }
}

int main() {
    while (1) {
        draw_screen();
        process_input();
        update_ball();
        usleep(30000); // Sleep for 30 ms
    }
    return 0;
}