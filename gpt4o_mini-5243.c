//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_SYMBOL 'O'
#define BRICK_SYMBOL '#'
#define PADDLE_SYMBOL '='

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;
int bricks[HEIGHT][WIDTH];

void setup() {
    paddle_pos = (WIDTH - PADDLE_WIDTH) / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;

    // Initialize bricks
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j % 4 == 0) {
                bricks[i][j] = 1; // Brick present
            } else {
                bricks[i][j] = 0; // Brick absent
            }
        }
    }
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH) {
                screen[i][j] = PADDLE_SYMBOL;
            } else if (i == ball_y && j == ball_x) {
                screen[i][j] = BALL_SYMBOL;
            } else if (bricks[i][j]) {
                screen[i][j] = BRICK_SYMBOL;
            } else {
                screen[i][j] = ' ';
            }
        }
    }
}

void render() {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
    fflush(stdout);
}

struct termios orig_termios;

void enable_raw_mode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

int kbhit() {
    int ch;
    struct termios oldt;

    tcgetattr(STDIN_FILENO, &oldt);
    struct termios newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= ~ECHO;
   
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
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

void update() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) ball_dx *= -1;
    if (ball_y <= 0) ball_dy *= -1;

    // Collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy *= -1;
    }

    // Collision with bricks
    if (bricks[ball_y][ball_x]) {
        bricks[ball_y][ball_x] = 0; // Remove brick
        ball_dy *= -1;
    }

    // Ball falls below paddle
    if (ball_y >= HEIGHT) {
        printf("Game Over!\n");
        exit(0);
    }
}

int main() {
    enable_raw_mode();
    setup();

    while (1) {
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && paddle_pos > 0) paddle_pos--;
            if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) paddle_pos++;
        }

        update();
        draw();
        render();
        usleep(100000); // Sleep for a short amount of time
    }
    
    disable_raw_mode();
    return 0;
}