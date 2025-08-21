//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICKS_ROW 8
#define BRICKS_COL 10

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y, ball_dx, ball_dy;
int bricks[BRICKS_ROW][BRICKS_COL];

void setup() {
    paddle_pos = WIDTH / 2 - 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = 1;
    ball_dy = -1;

    memset(bricks, 1, sizeof(bricks)); // Initialize bricks as present
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + 5) {
                screen[i][j] = '=';
            } else if (bricks[i / 2][j / 4] && (i % 2 == 0) && (j % 4 == 0)) {
                screen[i][j] = '#'; // Brick
            } else {
                screen[i][j] = ' '; // Empty space
            }
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
    printf("Ball Position: (%d, %d)\n", ball_x, ball_y);
}

void update() {
    // Move ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) ball_dx = -ball_dx; // Wall
    if (ball_y <= 0) ball_dy = -ball_dy; // Ceiling

    // Ball collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + 5) {
        ball_dy = -ball_dy;
    }

    // Ball collision with bricks
    if (ball_y < HEIGHT - 2 && ball_y >= 0 && ball_x >= 0 && ball_x < WIDTH) {
        int brick_row = ball_y / 2;
        int brick_col = ball_x / 4;
        if (bricks[brick_row][brick_col]) {
            bricks[brick_row][brick_col] = 0; // Remove brick
            ball_dy = -ball_dy; // Bounce off
        }
    }

    // Reset ball if it goes out of bounds
    if (ball_y >= HEIGHT) {
        printf("Game Over! The void embraces you...\n");
        exit(0);
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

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

void input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && paddle_pos > 0) paddle_pos--;
        if (ch == 'd' && paddle_pos < WIDTH - 5) paddle_pos++;
    }
}

int main() {
    setup();
    while (1) {
        draw();
        input();
        update();
        usleep(50000); // Sleep to control speed
    }
    return 0;
}