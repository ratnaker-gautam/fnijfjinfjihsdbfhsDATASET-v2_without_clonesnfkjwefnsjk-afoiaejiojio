//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 10
#define PADDLE_WIDTH 5
#define BALL 'o'
#define PADDLE '='
#define BRICK '#'
#define EMPTY ' '

char board[HEIGHT][WIDTH];
int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_x = WIDTH / 2, ball_y = HEIGHT - 2;
int ball_dx = 1, ball_dy = -1;
int bricks[HEIGHT][WIDTH] = {0};

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i < 3) {
                bricks[i][j] = 1;
            }
            board[i][j] = EMPTY;
        }
    }
}

void draw_board() {
    system("clear"); // Clears the terminal screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH) {
                board[i][j] = PADDLE;
            } 
            else if (bricks[i][j]) {
                board[i][j] = BRICK;
            } 
            else {
                board[i][j] = EMPTY;
            }
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
    printf("Use 'a' to move left and 'd' to move right. Press 'q' to quit.\n");
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int result = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
  
    if (result > 0) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void update_ball() {
    int next_x = ball_x + ball_dx;
    int next_y = ball_y + ball_dy;

    // Bounce off walls
    if (next_x < 0 || next_x >= WIDTH) {
        ball_dx = -ball_dx;
        next_x = ball_x + ball_dx; // Update next_x again after bouncing
    }

    // Bounce off paddle
    if (next_y == HEIGHT - 1 && next_x >= paddle_pos && next_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    } 
    // Hit a brick
    else if (next_y < HEIGHT && bricks[next_y][next_x]) {
        ball_dy = -ball_dy;
        bricks[next_y][next_x] = 0; // Remove brick
    }

    // Move ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // If ball falls below the paddle, the game is over
    if (ball_y >= HEIGHT) {
        printf("Game Over! The ball has fallen below the paddle.\n");
        exit(0);
    }
}

void handle_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && paddle_pos > 0) {
            paddle_pos--;
        } else if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) {
            paddle_pos++;
        } else if (ch == 'q') {
            exit(0); // Quit the game
        }
    }
}

int main() {
    init_board();
    while (true) {
        draw_board();
        update_ball();
        handle_input();
        usleep(100000); // Sleep for a while to control the speed of the game
    }
    return 0;
}