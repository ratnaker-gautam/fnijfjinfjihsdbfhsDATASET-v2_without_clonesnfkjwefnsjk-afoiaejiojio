//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICKS_ROWS 5
#define BRICKS_COLUMNS 10

char screen[HEIGHT][WIDTH];
bool bricks[BRICKS_ROWS][BRICKS_COLUMNS];
int paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_x = WIDTH / 2, ball_y = HEIGHT - 3;
int ball_dir_x = 1, ball_dir_y = -1;

void setup() {
    for (int i = 0; i < BRICKS_ROWS; i++) {
        for (int j = 0; j < BRICKS_COLUMNS; j++) {
            bricks[i][j] = true;
        }
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball_y && j == ball_x) {
                putchar('O'); // Ball
            } else if (i == HEIGHT - 1 && j >= paddle_x && j < paddle_x + PADDLE_WIDTH) {
                putchar('='); // Paddle
            } else if (bricks[i / 2][j / 4]) {
                putchar('#'); // Brick
            } else {
                putchar(' '); // Empty space
            }
        }
        putchar('\n');
    }
}

void update_ball() {
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x = -ball_dir_x; // Reverse direction
    }
    if (ball_y <= 0) {
        ball_dir_y = -ball_dir_y; // Reverse direction
    }

    // Ball collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dir_y = -ball_dir_y; // Reverse direction
        ball_y = HEIGHT - 3; // Position the ball above the paddle
    }

    // Ball collision with bricks
    if (ball_y >= 0 && ball_y < HEIGHT / 2) {
        if (bricks[ball_y / 2][ball_x / 4]) {
            bricks[ball_y / 2][ball_x / 4] = false; // Remove the brick
            ball_dir_y = -ball_dir_y; // Reverse direction
        }
    }

    // Ball falls below the paddle
    if (ball_y >= HEIGHT) {
        printf("Game Over!\n");
        exit(0);
    }
}

int kbhit(void) { 
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void update_paddle(int direction) {
    if (direction == 1 && paddle_x < WIDTH - PADDLE_WIDTH) {
        paddle_x++;
    } else if (direction == -1 && paddle_x > 0) {
        paddle_x--;
    }
}

int main() {
    setup();
    
    while (true) {
        draw();
        update_ball();

        if (kbhit()) {
            char ch = kbhit();
            if (ch == 'a') {
                update_paddle(-1); // Move left
            } else if (ch == 'd') {
                update_paddle(1); // Move right
            } else if (ch == 'q') {
                break; // Quit game
            }
        }

        usleep(100000); // Control game speed
    }
    
    return 0;
}