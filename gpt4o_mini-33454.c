//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 10

char paddle[5] = "====="; 
int paddle_pos = WIDTH / 2 - 2;
int ball_x = WIDTH / 2, ball_y = HEIGHT - 2;
int ball_dir_x = 1, ball_dir_y = -1;
int bricks[BRICK_ROWS][BRICK_COLS] = { 
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

struct termios orig_termios;

void read_terminal_settings() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios new_termios = orig_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_termios);
}

void reset_terminal_settings() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x >= paddle_pos && x < paddle_pos + 5) {
                printf("%c", paddle[x - paddle_pos]);
            } else if (y == ball_y && x == ball_x) {
                printf("O");
            } else if (bricks[y / 4][x / 4]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_ball() {
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    if (ball_x <= 0 || ball_x >= WIDTH - 1) ball_dir_x *= -1;
    if (ball_y <= 0) ball_dir_y *= -1;

    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + 5) {
        ball_dir_y *= -1;
    }

    if (ball_y >= HEIGHT) {
        printf("Game Over!\n");
        exit(0);
    }

    if (ball_y / 4 < BRICK_ROWS && ball_x / 4 < BRICK_COLS && bricks[ball_y / 4][ball_x / 4]) {
        bricks[ball_y / 4][ball_x / 4] = 0;
        ball_dir_y *= -1;
    }
}

void move_paddle(char direction) {
    if (direction == 'a' && paddle_pos > 0) paddle_pos--;
    if (direction == 'd' && paddle_pos < WIDTH - 5) paddle_pos++;
}

int main() {
    signal(SIGINT, reset_terminal_settings);
    read_terminal_settings();
    srand(time(0));

    while (1) {
        draw();
        update_ball();
        
        if (kbhit()) {
            char c = getchar();
            move_paddle(c);
        }

        usleep(50000);
    }

    reset_terminal_settings();
    return 0;
}