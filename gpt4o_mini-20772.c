//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 3
#define BRICK_COLUMNS 10
#define BRICK_WIDTH 4
#define BRICK_HEIGHT 1

char board[HEIGHT][WIDTH];
int paddle_x;
int ball_x;
int ball_y;
int ball_dx = 1;
int ball_dy = -1;
int bricks[BRICK_ROWS][BRICK_COLUMNS];

void init_game() {
    paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3; 

    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLUMNS; c++) {
            bricks[r][c] = 1;  // Initialize all bricks
        }
    }
}

void draw_board() {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            if (r == HEIGHT - 1 && c >= paddle_x && c < paddle_x + PADDLE_WIDTH) {
                board[r][c] = '=';
            } else if (bricks[r / BRICK_HEIGHT][c / BRICK_WIDTH] == 1 && r < BRICK_ROWS * BRICK_HEIGHT) {
                board[r][c] = '#';
            } else {
                board[r][c] = ' ';
            }
        }
    }
    board[ball_y][ball_x] = 'o';  // Draw ball
}

void clear_board() {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            board[r][c] = ' ';
        }
    }
}

void print_board() {
    clear_board();
    draw_board();
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            printf("%c", board[r][c]);
        }
        printf("\n");
    }
    printf("Use 'a' to move left, 'd' to move right. Press 'q' to quit.\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }

    return 0;
}

void process_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle_x > 0) {
            paddle_x--;
        } else if (c == 'd' && paddle_x < WIDTH - PADDLE_WIDTH) {
            paddle_x++;
        } else if (c == 'q') {
            exit(0);
        }
    }
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Boundary collision
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    }

    // Paddle collision
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    }

    // Brick collision
    if (ball_y < BRICK_ROWS * BRICK_HEIGHT) {
        int brick_row = ball_y / BRICK_HEIGHT;
        int brick_col = ball_x / BRICK_WIDTH;

        if (bricks[brick_row][brick_col] == 1) {
            bricks[brick_row][brick_col] = 0; // Remove brick
            ball_dy = -ball_dy;
        }
    }

    // Check for game over
    if (ball_y >= HEIGHT) {
        printf("Game Over! You lost!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    init_game();

    while (1) {
        print_board();
        process_input();
        update_ball();
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}