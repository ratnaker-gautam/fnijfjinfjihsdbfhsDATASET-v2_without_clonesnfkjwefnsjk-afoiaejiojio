//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICKS_Y 5
#define BRICKS_X 10

char board[HEIGHT][WIDTH + 1];
int paddle_pos = (WIDTH - PADDLE_WIDTH) / 2;
int ball_x = WIDTH / 2;
int ball_y = HEIGHT - 2;
int ball_dx = 1;
int ball_dy = -1;
int bricks[BRICKS_Y][BRICKS_X] = { 1 };

void setupBoard() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1) {
                board[y][x] = ' ';
            } else {
                board[y][x] = ' ';
            }
        }
        board[y][WIDTH] = '\0';
    }
    
    for (int y = 0; y < BRICKS_Y; y++) {
        for (int x = 0; x < BRICKS_X; x++) {
            if (bricks[y][x]) {
                board[y + 1][x * 4 + 2] = '#';
                board[y + 1][x * 4 + 3] = '#';
                board[y + 1][x * 4 + 4] = '#';
            }
        }
    }
}

void drawBoard() {
    system("clear"); // Clear the screen for Linux
    printf("      Medieval Breakout Game      \n");
    printf("          ---===o===---           \n");
    for (int y = 0; y < HEIGHT; y++) {
        if (y == HEIGHT - 1) {
            for (int x = 0; x < WIDTH; x++) {
                if (x >= paddle_pos && x < paddle_pos + PADDLE_WIDTH) {
                    board[y][x] = '#';
                } else {
                    board[y][x] = ' ';
                }
            }
            board[y][WIDTH-1] = '\0';
        }
        printf("%s\n", board[y]);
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

void movePaddle(int dir) {
    paddle_pos += dir;
    if (paddle_pos < 0) paddle_pos = 0;
    if (paddle_pos > WIDTH - PADDLE_WIDTH) paddle_pos = WIDTH - PADDLE_WIDTH;
}

void updateBall() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx *= -1;
    }
    if (ball_y <= 0) {
        ball_dy *= -1;
    }

    // Ball collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy *= -1;
    }

    // Ball collision with bricks
    if (ball_y > 0 && ball_y < HEIGHT - 2) {
        int brick_x = ball_x / 4;
        int brick_y = ball_y - 1;
        if (brick_x < BRICKS_X && brick_x >= 0 && bricks[brick_y][brick_x]) {
            bricks[brick_y][brick_x] = 0; // Break the brick
            ball_dy *= -1;
        }
    }

    if (ball_y >= HEIGHT) {
        printf("Game Over! The ball has fallen.\n");
        exit(0);
    }
}

int main() {
    setupBoard();
    
    while (1) {
        drawBoard();
        updateBall();
        if (kbhit()) {
            char c = getchar();
            if (c == 'a') movePaddle(-2);
            else if (c == 'd') movePaddle(2);
            else if (c == 'q') break; // Quit game
        }
        usleep(100000); // Sleep for 0.1 seconds
    }

    printf("Thanks for playing!\n");
    return 0;
}