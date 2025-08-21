//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define BOARD_WIDTH 30
#define BOARD_HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 2
#define NUM_BRICKS (BOARD_WIDTH / BRICK_WIDTH)

char board[BOARD_HEIGHT][BOARD_WIDTH];
int paddle_pos;
int ball_x, ball_y, ball_dir_x, ball_dir_y;
int score = 0;

void init_board() {
    // Initialize the board with bricks and an empty area
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (i < 4 && j % BRICK_WIDTH == 0 && j / BRICK_WIDTH < NUM_BRICKS) {
                board[i][j] = '#'; // Set brick
                for (int k = 1; k < BRICK_WIDTH; k++) {
                    board[i][j + k] = '@';
                }
            } else {
                board[i][j] = ' '; // Set empty space
            }
        }
    }
    paddle_pos = (BOARD_WIDTH - PADDLE_WIDTH) / 2; // Centrally position the paddle
    ball_x = BOARD_WIDTH / 2;
    ball_y = BOARD_HEIGHT - 2;
    ball_dir_x = 1; // Ball direction
    ball_dir_y = -1;
}

void draw_board() {
    system("clear"); // Clear the console
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (i == BOARD_HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH) {
                board[i][j] = '='; // Draw paddle
            }
            putchar(board[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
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
        return 1; // Keypress detected
    }
    return 0; // No keypress
}

void update_ball() {
    // Move the ball
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Collision with walls
    if (ball_x <= 0 || ball_x >= BOARD_WIDTH - 1) {
        ball_dir_x *= -1; // Change direction
    }
    if (ball_y <= 0) {
        ball_dir_y *= -1; // Change direction
    }

    // Collision with paddle
    if (ball_y == BOARD_HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dir_y *= -1; // Bounce the ball
    }

    // Collision with bricks
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < NUM_BRICKS; j++) {
            int brick_x = j * BRICK_WIDTH;
            int brick_y = i;
            if (ball_x >= brick_x && ball_x < brick_x + BRICK_WIDTH && ball_y == brick_y) {
                board[brick_y][brick_x] = ' '; // Remove brick
                ball_dir_y *= -1; // Bounce the ball
                score += 10; // Increase score
            }
        }
    }

    // Ball falls into abyss
    if (ball_y >= BOARD_HEIGHT) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
}

void move_paddle(int direction) {
    if (direction == -1 && paddle_pos > 0) {
        paddle_pos--; // Move left
    } else if (direction == 1 && paddle_pos < BOARD_WIDTH - PADDLE_WIDTH) {
        paddle_pos++; // Move right
    }
}

int main() {
    init_board();
    while (1) {
        draw_board();
        update_ball();
        
        // Check for key press
        if (kbhit()) {
            char c = getchar();
            if (c == 'a') move_paddle(-1); // Move paddle left
            if (c == 'd') move_paddle(1); // Move paddle right
        }
       
        usleep(100000); // Sleep for a while (adjust speed)
    }
    return 0;
}