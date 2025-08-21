//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICKS 20

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;
int bricks[BRICKS][3]; // x, y, active

void init_game() {
    paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;

    for (int i = 0; i < BRICKS; i++) {
        bricks[i][0] = (i % 10) * 4 + 2; // X position
        bricks[i][1] = i / 10 + 1;        // Y position
        bricks[i][2] = 1;                  // Active
    }
}

void draw_screen() {
    // Clear the screen
    printf("\033[H\033[J");
    
    // Draw bricks
    for (int i = 0; i < BRICKS; i++) {
        if (bricks[i][2]) {
            screen[bricks[i][1]][bricks[i][0]] = '#';
        }
    }
    
    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle_pos + i < WIDTH) {
            screen[HEIGHT - 1][paddle_pos + i] = '=';
        }
    }

    // Draw ball
    screen[ball_y][ball_x] = 'O';

    // Show the screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (screen[y][x] == '\0') {
                printf(" ");
            } else {
                printf("%c", screen[y][x]);
            }
            screen[y][x] = '\0'; // Clear screen buffer
        }
        printf("\n");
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
    int c = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    return c;
}

void update_game() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx; // Bounce off walls
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Bounce off top
    }
    if (ball_y == HEIGHT - 1) {
        if (ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
            ball_dy = -ball_dy; // Bounce off paddle
        } else {
            printf("Game Over!\n");
            exit(0); // End game if ball hits the bottom
        }
    }

    // Check for collision with bricks
    for (int i = 0; i < BRICKS; i++) {
        if (bricks[i][2] && ball_x == bricks[i][0] && ball_y == bricks[i][1]) {
            bricks[i][2] = 0; // Deactivate brick
            ball_dy = -ball_dy; // Bounce back
        }
    }
}

void move_paddle(int dir) {
    paddle_pos += dir;
    if (paddle_pos < 0) {
        paddle_pos = 0; // Paddle can't move off the left screen
    }
    if (paddle_pos > WIDTH - PADDLE_WIDTH) {
        paddle_pos = WIDTH - PADDLE_WIDTH; // Paddle can't exceed screen
    }
}

int main() {
    init_game();
    while (1) {
        draw_screen();
        update_game();
        usleep(100000); // Control game speed

        if (kbhit() != EOF) {
            int c = getchar();
            if (c == 'a') {
                move_paddle(-1); // Move left
            }
            if (c == 'd') {
                move_paddle(1);  // Move right
            }
        }
    }
    return 0;
}