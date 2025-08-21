//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>
#include <signal.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_WIDTH 7
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '='
#define BRICK_SYMBOL '#'
#define EMPTY_SYMBOL ' '

char board[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dir_x, ball_dir_y;
bool game_over = false;

void initialize_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH) {
                board[i][j] = PADDLE_SYMBOL;
            } else if (i < 5 && j % 3 == 0) {
                board[i][j] = BRICK_SYMBOL;
            } else {
                board[i][j] = EMPTY_SYMBOL;
            }
        }
    }
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dir_x = 1;
    ball_dir_y = -1;
}

void display_board() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(board[i][j]);
        }
        putchar('\n');
    }
}

void update_ball() {
    board[ball_y][ball_x] = EMPTY_SYMBOL; // Clear the ball's previous position
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x *= -1;
    }
    if (ball_y <= 0) {
        ball_dir_y *= -1;
    }

    // Collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dir_y *= -1;
    }

    // Game over condition
    if (ball_y >= HEIGHT) {
        game_over = true;
        return;
    }

    // Collision with bricks
    if (ball_y < 5 && board[ball_y][ball_x] == BRICK_SYMBOL) {
        ball_dir_y *= -1;
        board[ball_y][ball_x] = EMPTY_SYMBOL; // Remove brick
    }

    board[ball_y][ball_x] = BALL_SYMBOL; // Draw the ball in the new position
}

void move_paddle(int direction) {
    if (direction == 1 && paddle_pos + PADDLE_WIDTH < WIDTH) {
        board[HEIGHT - 1][paddle_pos] = EMPTY_SYMBOL; // Clear paddle position
        paddle_pos++;
    } else if (direction == -1 && paddle_pos > 0) {
        board[HEIGHT - 1][paddle_pos + PADDLE_WIDTH - 1] = EMPTY_SYMBOL; // Clear paddle position
        paddle_pos--;
    }
    // Redraw paddle
    for (int j = paddle_pos; j < paddle_pos + PADDLE_WIDTH; j++) {
        board[HEIGHT - 1][j] = PADDLE_SYMBOL;
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void handle_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' || ch == 'A') {
            move_paddle(-1);
        } else if (ch == 'd' || ch == 'D') {
            move_paddle(1);
        } else if (ch == 'q' || ch == 'Q') {
            game_over = true;
        }
    }
}

void signal_handler(int signum) {
    game_over = true;
}

int main() {
    signal(SIGINT, signal_handler);
    paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;

    initialize_board();

    while (!game_over) {
        handle_input();
        update_ball();
        display_board();
        usleep(100000); // Delay for a smoother animation
    }

    printf("Game Over! Thanks for playing!\n");
    return 0;
}