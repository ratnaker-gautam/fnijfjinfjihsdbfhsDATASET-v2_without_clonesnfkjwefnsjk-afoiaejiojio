//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLUMNS 10
#define BRICK_WIDTH 4
#define BRICK_HEIGHT 1

char screen[HEIGHT][WIDTH + 1];
int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;
bool bricks[BRICK_ROWS][BRICK_COLUMNS];

void setup() {
    // Initialize the ball position
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    // Initialize bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            bricks[i][j] = true; // All bricks are present
        }
    }
}

void draw() {
    // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0'; // Null-terminate the string
    }

    // Draw the paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (i + paddle_pos < WIDTH) {
            screen[HEIGHT - 1][i + paddle_pos] = '=';
        }
    }

    // Draw the ball
    if (ball_x >= 0 && ball_x < WIDTH && ball_y < HEIGHT) {
        screen[ball_y][ball_x] = 'O';
    }

    // Draw the bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            if (bricks[i][j]) {
                for (int k = 0; k < BRICK_WIDTH; k++) {
                    int brick_x = j * BRICK_WIDTH + k;
                    if (brick_x < WIDTH && i < HEIGHT - 1) {
                        screen[i][brick_x] = '#';
                    }
                }
            }
        }
    }

    // Print to the terminal
    printf("\033[H\033[J"); // Clear terminal
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

bool is_sound_playing() {
    return false; // Stub for sound functionality
}

int kbhit() {
    struct termios oldt, newt;
    int oldf; 
    int ch;
    int oldf_flag;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void game_loop() {
    while (true) {
        if (kbhit()) {
            int ch = getchar();
            if (ch == 'q') break; // Quit the game
            else if (ch == 'a' && paddle_pos > 0) paddle_pos--;
            else if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) paddle_pos++;
        }

        // Update ball position
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Ball collision with walls
        if (ball_x <= 0 || ball_x >= WIDTH - 1) ball_dx *= -1; // Wall collision
        if (ball_y <= 0) ball_dy *= -1; // Ceiling collision
        if (ball_y >= HEIGHT - 1) {
            printf("Game Over! The ball fell out!\n");
            break;
        }

        // Ball collision with paddle
        if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
            ball_dy *= -1;
        }

        // Ball collision with bricks
        for (int i = 0; i < BRICK_ROWS; i++) {
            for (int j = 0; j < BRICK_COLUMNS; j++) {
                if (bricks[i][j]) {
                    int brick_x_start = j * BRICK_WIDTH;
                    int brick_x_end = brick_x_start + BRICK_WIDTH;
                    int brick_y = i;
                    if (ball_y == brick_y && ball_x >= brick_x_start && ball_x < brick_x_end) {
                        bricks[i][j] = false; // Remove brick
                        ball_dy *= -1; // Bounce back
                    }
                }
            }
        }

        draw();
        usleep(100000); // Control the frame rate
    }
}

int main() {
    setup();
    game_loop();
    return 0;
}