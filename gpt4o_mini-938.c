//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 8
#define BALL_CHAR 'O'
#define PADDLE_CHAR '='
#define BRICK_CHAR '#'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    bool active;
} Brick;

Brick bricks[5][10]; // 5 rows, 10 columns of bricks
Ball ball;
Paddle paddle;

void init_game() {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10; j++) {
            bricks[i][j].active = true;
        }
    }
    ball.x = WIDTH / 2; ball.y = HEIGHT - 2;
    ball.dir_x = 1; ball.dir_y = -1;

    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = HEIGHT - 1;
}

void draw_screen() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == ball.y && x == ball.x) {
                printf("%c", BALL_CHAR);
            } else if (y == paddle.y && x >= paddle.x && x < paddle.x + PADDLE_WIDTH) {
                printf("%c", PADDLE_CHAR);
            } else if (bricks[y / 4][x / 4].active) {
                printf("%c", BRICK_CHAR);
            } else {
                printf("%c", EMPTY_CHAR);
            }
        }
        printf("\n");
    }
}

bool check_collision() {
    // Check brick collision
    if (bricks[ball.y / 4][ball.x / 4].active) {
        ball.dir_y = -ball.dir_y;
        bricks[ball.y / 4][ball.x / 4].active = false;
        return true;
    }
    // Check paddle collision
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.dir_y = -1; // Bounce back
        return true;
    }
    // Check wall collision
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dir_x = -ball.dir_x; // Bounce left/right
    }
    if (ball.y <= 0) {
        ball.dir_y = -ball.dir_y; // Bounce up
    }
    if (ball.y >= HEIGHT) {
        return false; // Game over
    }
    return true;
}

// Setting up terminal for non-blocking input
void init_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO); 
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

void reset_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag |= (ICANON | ECHO); 
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

char get_char() {
    char buf = 0;
    struct timeval timeout = {0, 10000}; // 10 ms
    fd_set readfds;

    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    if (select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout)) {
        read(STDIN_FILENO, &buf, 1);
    }
    return buf;
}

void update_game() {
    ball.x += ball.dir_x;
    ball.y += ball.dir_y;
}

int main() {
    init_terminal();
    init_game();
    
    char input;
    bool running = true;

    while (running) {
        draw_screen();
        input = get_char();
        if (input == 'a' && paddle.x > 0) {
            paddle.x--;
        } else if (input == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x++;
        }
        running = check_collision();
        update_game();
        usleep(100000); // Delay to control the frame rate
    }

    reset_terminal();
    printf("Game Over!\n");
    return 0;
}