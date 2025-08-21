//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '-'
#define BRICK_SYMBOL '#'
#define BRICK_ROWS 5
#define BRICK_COLS 10

char grid[HEIGHT][WIDTH];
int paddle_pos = (WIDTH / 2) - (PADDLE_WIDTH / 2);
int ball_x, ball_y;
int ball_dir_x = 1, ball_dir_y = -1;
int score = 0;
int game_over = 0;

void init_game() {
    memset(grid, ' ', sizeof(grid));
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (j * 5 < WIDTH) {
                grid[i][j * 5] = BRICK_SYMBOL;
            }
        }
    }
    paddle_pos = (WIDTH / 2) - (PADDLE_WIDTH / 2);
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    score = 0;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH) {
                putchar(PADDLE_SYMBOL);
            } else {
                putchar(grid[i][j]);
            }
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf, ch;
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

void update_ball() {
    grid[ball_y][ball_x] = ' ';

    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x = -ball_dir_x;
    }
    if (ball_y <= 0) {
        ball_dir_y = -ball_dir_y;
    } else if (ball_y == HEIGHT - 1) {
        if (ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
            ball_dir_y = -ball_dir_y;
            score += 10;
        } else {
            game_over = 1;
        }
    }

    if (grid[ball_y][ball_x] == BRICK_SYMBOL) {
        ball_dir_y = -ball_dir_y;
        grid[ball_y][ball_x] = ' ';
        score += 5;
    }

    grid[ball_y][ball_x] = BALL_SYMBOL;
}

void move_paddle(int direction) {
    if (direction == 1 && paddle_pos < WIDTH - PADDLE_WIDTH) {
        paddle_pos++;
    } else if (direction == -1 && paddle_pos > 0) {
        paddle_pos--;
    }
}

void sigint_handler(int signum) {
    game_over = 1;
}

int main() {
    signal(SIGINT, sigint_handler);
    init_game();

    while (!game_over) {
        draw();
        update_ball();

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                move_paddle(-1);
            } else if (ch == 'd') {
                move_paddle(1);
            }
        }
        usleep(200000); // controls speed of the game
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}