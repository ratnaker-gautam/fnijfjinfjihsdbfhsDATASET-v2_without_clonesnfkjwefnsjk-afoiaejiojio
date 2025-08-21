//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 6
#define BRICK_ROWS 6
#define BRICK_COLS 10
#define EMPTY ' '
#define BRICK '#'
#define PADDLE '='
#define BALL 'O'

char grid[HEIGHT][WIDTH];
int ball_x, ball_y;
int paddle_x;
int brick_count = BRICK_ROWS * BRICK_COLS;
int dx = 1, dy = -1;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = EMPTY;

    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            grid[i][j + 15] = BRICK;

    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;

    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            putchar(grid[i][j]);
        putchar('\n');
    }
    printf("Paddle: ");
    for (int i = 0; i < PADDLE_WIDTH; i++)
        putchar(PADDLE);
    putchar('\n');
}

void move_ball() {
    grid[ball_y][ball_x] = EMPTY; // clear ball's previous position

    // Check for collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) dx = -dx;
    if (ball_y <= 0) dy = -dy;

    // Check for collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        dy = -dy;
        // Shape-shift the paddle randomly
        if (rand() % 2) {
            paddle_x += (rand() % 3) - 1; // Shift left, right, or stay
            if (paddle_x < 0) paddle_x = 0;
            if (paddle_x > WIDTH - PADDLE_WIDTH) paddle_x = WIDTH - PADDLE_WIDTH;
        }
    }

    // Check for collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (grid[i][j + 15] == BRICK && (ball_x == j + 15 && ball_y == i)) {
                grid[i][j + 15] = EMPTY; // Destroy the brick
                dy = -dy;
                brick_count--;
            }
        }
    }

    // Move the ball
    ball_x += dx;
    ball_y += dy;

    // Check for game over
    if (ball_y >= HEIGHT) {
        printf("Game Over!\n");
        exit(0);
    }

    grid[ball_y][ball_x] = BALL; // draw new ball position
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

void update_paddle() {
    if (kbhit()) {
        int ch = getchar();
        if (ch == 'a' && paddle_x > 0) paddle_x--;
        if (ch == 'd' && paddle_x < WIDTH - PADDLE_WIDTH) paddle_x++;
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    while (brick_count > 0) {
        draw();
        update_paddle();
        move_ball();
        usleep(50000); // control the speed of the game
    }

    printf("You Win!\n");
    return 0;
}