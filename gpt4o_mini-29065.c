//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define BRICK_WIDTH 4
#define BRICK_HEIGHT 1

char screen[HEIGHT][WIDTH];
int paddle_x;
int ball_x, ball_y;
int ball_dx = 1;
int ball_dy = -1;
int bricks[BRICK_ROWS][BRICK_COLS] = {1};

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void initialize_screen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }
}

void draw_paddle() {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle_x + i < WIDTH) {
            screen[HEIGHT - 1][paddle_x + i] = '-';
        }
    }
}

void draw_ball() {
    screen[ball_y][ball_x] = 'o';
}

void draw_bricks() {
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (bricks[r][c]) {
                for (int i = 0; i < BRICK_WIDTH; i++) {
                    if (c * BRICK_WIDTH + i < WIDTH && r < HEIGHT - 1) {
                        screen[r][c * BRICK_WIDTH + i] = '#';
                    }
                }
            }
        }
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

void render() {
    clear_screen();
    draw_bricks();
    draw_paddle();
    draw_ball();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
}

void update() {
    screen[ball_y][ball_x] = ' '; // Clear the old ball position

    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx; // Change direction
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Change direction
    }
    if (ball_y >= HEIGHT - 1) {
        printf("Game Over! Ball fell off the bottom.\n");
        exit(0); // Ball fell off the screen
    }

    // Collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy = -ball_dy; // Change direction
    }

    // Collision with bricks
    if (ball_y < BRICK_ROWS && ball_x >= 0 && ball_x < WIDTH) {
        if (bricks[ball_y][ball_x / BRICK_WIDTH]) {
            bricks[ball_y][ball_x / BRICK_WIDTH] = 0; // Destroy brick
            ball_dy = -ball_dy; // Change direction
        }
    }

    screen[ball_y][ball_x] = 'o'; // Draw the ball in new position
}

int main() {
    srand(time(NULL));
    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    initialize_screen();

    while (1) {
        render();
        update();
        
        // Paddle movement
        if (getch() == 'a') {
            paddle_x = (paddle_x > 0) ? paddle_x - 1 : 0;
        } else if (getch() == 'd') {
            paddle_x = (paddle_x + PADDLE_WIDTH < WIDTH) ? paddle_x + 1 : paddle_x;
        }

        usleep(100000); // Control speed
    }

    return 0;
}