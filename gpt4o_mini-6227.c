//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <stdbool.h>

#define WIDTH 30
#define HEIGHT 10
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char buffer[HEIGHT][WIDTH + 1];
bool bricks[BRICK_ROWS][BRICK_COLS] = {true}; 
int paddle_pos;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;

void clear_screen() {
    printf("\033[H\033[J");
}

void draw() {
    clear_screen();
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH + 1; i++) {
            if (i == WIDTH) {
                putchar('\n');
                continue;
            }
            if (j == HEIGHT - 1) {
                if (i >= paddle_pos && i < paddle_pos + PADDLE_WIDTH) {
                    putchar('=');
                } else {
                    putchar(' ');
                }
            } else if (bricks[j][i / 3] && i % 3 == 0) {
                putchar('#');
            } else if (j == ball_y && i == ball_x) {
                putchar('O');
            } else {
                putchar(' ');
            }
        }
    }
}

struct termios original;

void setup_terminal() {
    struct termios new_settings;
    tcgetattr(0, &original);
    new_settings = original;
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &new_settings);
}

void restore_terminal() {
    tcsetattr(0, TCSANOW, &original);
}

int kbhit() {
    struct termios oldt;
    tcgetattr(0, &oldt);
    struct termios newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    int oldf = fcntl(0, F_GETFL, 0);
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

void reset_game() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    paddle_pos = (WIDTH - PADDLE_WIDTH) / 2;
    memset(bricks, true, sizeof(bricks));
}

void check_collision() {
    if (ball_x < 0 || ball_x >= WIDTH) {
        ball_dx = -ball_dx; 
    }
    if (ball_y < 0) {
        ball_dy = -ball_dy; 
    }
    if (ball_y == HEIGHT - 1) {
        if (ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
            ball_dy = -ball_dy;
        } else {
            printf("Game Over! Press any key to restart.\n");
            getchar();
            reset_game();
        }
    }
    if (ball_y < BRICK_ROWS && bricks[ball_y][ball_x / 3]) {
        bricks[ball_y][ball_x / 3] = false;
        ball_dy = -ball_dy; 
    }
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;
}

void move_paddle(int direction) {
    paddle_pos += direction;
    if (paddle_pos < 0) {
        paddle_pos = 0;
    } else if (paddle_pos > WIDTH - PADDLE_WIDTH) {
        paddle_pos = WIDTH - PADDLE_WIDTH;
    }
}

int main() {
    signal(SIGINT, restore_terminal);
    setup_terminal();
    reset_game();
    
    while (true) {
        draw();
        if (kbhit()) {
            char c = getchar();
            if (c == 'a') {
                move_paddle(-1);
            } else if (c == 'd') {
                move_paddle(1);
            }
        }
        check_collision();
        update_ball();
        usleep(100000);
    }
    
    restore_terminal();
    return 0;
}