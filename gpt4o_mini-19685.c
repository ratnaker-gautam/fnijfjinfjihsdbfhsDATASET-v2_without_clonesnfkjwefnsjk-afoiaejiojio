//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 3
#define BRICK_COLS 10
#define BRICK_WIDTH 4
#define BRICK_HEIGHT 1

char board[HEIGHT][WIDTH];
int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_x = WIDTH / 2, ball_y = HEIGHT - 3;
int ball_dx = 1, ball_dy = -1;
bool bricks[BRICK_ROWS][BRICK_COLS] = { true };

void setup_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1) {
                board[i][j] = '-';
            } else if (j == 0 || j == WIDTH - 1) {
                board[i][j] = '|';
            } else {
                board[i][j] = ' ';
            }
        }
    }
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (bricks[r][c]) {
                int brick_x = c * BRICK_WIDTH + 1;
                int brick_y = r + 1;
                for (int b = 0; b < BRICK_WIDTH; b++) {
                    board[brick_y][brick_x + b] = '#';
                }
            }
        }
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball_y && j == ball_x) {
                printf("O");
            } else if (i == HEIGHT - 2 && j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH) {
                printf("=");
            } else {
                printf("%c", board[i][j]);
            }
        }
        printf("\n");
    }
}

void move_ball() {
    if (ball_x == 0 || ball_x == WIDTH - 1) ball_dx *= -1;  // Bounce off walls
    if (ball_y == 0) ball_dy *= -1;  // Bounce off ceiling

    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy *= -1;  // Bounce off paddle
    }
    
    if (ball_y == HEIGHT - 1) {
        printf("Game Over! You let the ball fall! :(\n");
        exit(0);
    }

    // Check for brick collision
    if (ball_y > 0) {
        int br_row = ball_y - 1;
        int br_col = (ball_x - 1) / BRICK_WIDTH;
        if (br_row < BRICK_ROWS && br_col < BRICK_COLS && bricks[br_row][br_col]) {
            bricks[br_row][br_col] = false;  // destroy brick
            ball_dy *= -1;  // Bounce off brick
        }
    }

    ball_x += ball_dx;
    ball_y += ball_dy;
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
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void handle_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle_pos > 1) {
            paddle_pos -= 2;  // Move left
        } else if (c == 'd' && paddle_pos + PADDLE_WIDTH < WIDTH - 1) {
            paddle_pos += 2;  // Move right
        }
    }
}

int main() {
    printf("Welcome to the Cheerful Breakout Game!\n");
    printf("Use 'a' to move left and 'd' to move right!\n");
    setup_board();
    
    while (true) {
        draw();
        handle_input();
        move_ball();
        usleep(100000); // Control the speed of the game
    }

    return 0;
}