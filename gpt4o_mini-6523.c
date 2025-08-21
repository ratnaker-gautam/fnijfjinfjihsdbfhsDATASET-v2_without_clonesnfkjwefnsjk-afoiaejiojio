//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define INITIAL_BALL_X 20
#define INITIAL_BALL_Y 10

char screen[HEIGHT][WIDTH];

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_game() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
}

void init_screen() {
    memset(screen, ' ', sizeof(screen));
    for (int x = 0; x < WIDTH; x++) {
        screen[0][x] = '#'; // Top wall
        screen[HEIGHT-1][x] = '#'; // Bottom wall
    }
    for (int y = 1; y < HEIGHT - 1; y++) {
        screen[y][0] = '#'; // Left wall
        screen[y][WIDTH-1] = '#'; // Right wall
    }
}

void create_bricks() {
    for (int y = 1; y < 5; y++) {
        for (int x = 1; x < WIDTH - 1; x += 2) {
            screen[y][x] = 'X'; // Bricks
        }
    }
}

int kbhit() {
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

void read_input(int *paddle_x) {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && *paddle_x > 1) {
            (*paddle_x)--;
        } else if (ch == 'd' && *paddle_x < WIDTH - PADDLE_WIDTH - 1) {
            (*paddle_x)++;
        } else if (ch == 'q') { // Quit the game
            exit(0);
        }
    }
}

void update_ball(int *ball_x, int *ball_y, int *dir_x, int *dir_y, int paddle_x) {
    if (screen[*ball_y][*ball_x] == 'X') {
        screen[*ball_y][*ball_x] = ' '; // Destroy brick
        *dir_y = -(*dir_y); // Reverse direction
    }
    if (*ball_y == HEIGHT - 2 && *ball_x >= paddle_x && *ball_x < paddle_x + PADDLE_WIDTH) {
        *dir_y = -(*dir_y); // Bounce off paddle
    }

    if (*ball_x <= 1 || *ball_x >= WIDTH - 2)
        *dir_x = -(*dir_x); // Bounce off vertical walls

    if (*ball_y <= 1) 
        *dir_y = -(*dir_y); // Bounce off top wall

    *ball_x += *dir_x;
    *ball_y += *dir_y;
}

int main() {
    int paddle_x = (WIDTH - PADDLE_WIDTH) / 2;
    int ball_x = INITIAL_BALL_X;
    int ball_y = INITIAL_BALL_Y;
    int dir_x = 1, dir_y = 1;

    init_screen();
    create_bricks();

    while (1) {
        memset(screen, ' ', sizeof(screen));
        init_screen();
        for (int i = paddle_x; i < paddle_x + PADDLE_WIDTH; i++) {
            screen[HEIGHT - 2][i] = '='; // Paddle
        }
        screen[ball_y][ball_x] = 'O'; // Ball

        draw_game();
        read_input(&paddle_x);
        update_ball(&ball_x, &ball_y, &dir_x, &dir_y, paddle_x);
        usleep(100000); // Frame rate
    }
    return 0;
}