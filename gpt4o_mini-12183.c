//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define SCREEN_WIDTH 40
#define SCREEN_HEIGHT 20
#define PADDLE_WIDTH 5
#define BALL_CHAR 'O'
#define PADDLE_CHAR '='
#define BRICK_CHAR '#'
#define EMPTY_SPACE ' '

char screen[SCREEN_HEIGHT][SCREEN_WIDTH];
int paddle_x, ball_x, ball_y;
int ball_dx, ball_dy;

void init_game() {
    paddle_x = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = SCREEN_WIDTH / 2;
    ball_y = SCREEN_HEIGHT - 3;
    ball_dx = 1;
    ball_dy = -1;

    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            if (y < 2) {
                screen[y][x] = BRICK_CHAR;
            } else {
                screen[y][x] = EMPTY_SPACE;
            }
        }
    }
}

void draw_screen() {
    printf("\033[2J"); // Clear screen
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
    // Draw the paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle_x + i < SCREEN_WIDTH) {
            screen[SCREEN_HEIGHT - 1][paddle_x + i] = PADDLE_CHAR;
        }
    }

    // Draw the ball
    screen[ball_y][ball_x] = BALL_CHAR;
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (res > 0) ? (int)ch : 0;
}

void update_ball() {
    if (ball_x <= 0 || ball_x >= SCREEN_WIDTH - 1) {
        ball_dx = -ball_dx; // Bounce off side walls
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Bounce off top wall
    }
    
    // Check paddle
    if (ball_y == SCREEN_HEIGHT - 2 && (ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH)) {
        ball_dy = -ball_dy;
    }
    
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for game over
    if (ball_y >= SCREEN_HEIGHT) {
        printf("Game Over!\n");
        exit(0);
    }
}

int main() {
    init_game();
    draw_screen();

    while (1) {
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && paddle_x > 0) {
                paddle_x--;
            } else if (ch == 'd' && paddle_x < SCREEN_WIDTH - PADDLE_WIDTH) {
                paddle_x++;
            }
        }
        update_ball();
        draw_screen();
        usleep(100000);
    }

    return 0;
}