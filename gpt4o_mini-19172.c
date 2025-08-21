//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_WIDTH 5

char board[HEIGHT][WIDTH + 1];
int paddle_pos;
int ball_x, ball_y;
int ball_dx, ball_dy;
int bricks[HEIGHT][WIDTH] = {0};

void init_game() {
    paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;
    ball_dx = 1;
    ball_dy = -1;

    // Initialize bricks
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j % 2 == 0) {
                bricks[i][j] = 1; // Create a brick
            }
        }
    }
}

void draw_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bricks[i][j]) {
                board[i][j] = '#'; // Brick
            } else {
                board[i][j] = ' ';
            }
        }
    }
    board[HEIGHT - 1][paddle_pos] = 'P'; // Paddle
    board[ball_y][ball_x] = 'O'; // Ball
    board[HEIGHT - 1][WIDTH] = '\0'; // End of string

    // Render board
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", board[i]);
    }
}

void update_ball() {
    // Move the ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx; // Bounce back
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Bounce back
    }

    // Collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    }

    // Collision with bricks
    if (ball_y < HEIGHT / 2 && bricks[ball_y][ball_x]) {
        ball_dy = -ball_dy;
        bricks[ball_y][ball_x] = 0; // Break the brick
    }

    // Check if the ball is lost
    if (ball_y >= HEIGHT) {
        printf("Game Over!\n");
        exit(0);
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

    int c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void move_paddle(int direction) {
    paddle_pos += direction;
    if (paddle_pos < 0) paddle_pos = 0;
    if (paddle_pos > WIDTH - PADDLE_WIDTH) paddle_pos = WIDTH - PADDLE_WIDTH;
}

int main() {
    init_game();
    while (1) {
        draw_board();
        update_ball();

        if (kbhit()) {
            char key = getchar();
            if (key == 'a') {
                move_paddle(-1);
            } else if (key == 'd') {
                move_paddle(1);
            } else if (key == 'q') {
                break; // Quit the game
            }
        }

        usleep(100000); // Sleep for a while
    }
    return 0;
}