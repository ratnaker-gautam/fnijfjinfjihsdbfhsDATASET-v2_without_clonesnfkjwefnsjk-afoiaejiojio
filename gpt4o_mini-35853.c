//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PADDLE_WIDTH 4
#define BRICK_ROWS 3
#define BRICK_COLUMNS 5

char board[HEIGHT][WIDTH];
int ballX, ballY;
int ballDirX = 1, ballDirY = 1;
int paddleX;
int score = 0;
int lives = 3;
int gameRunning = 1;

void init_board() {
    memset(board, ' ', sizeof(board));
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            board[i + 1][j + 2] = '#'; // Create bricks
        }
    }
    paddleX = (WIDTH - PADDLE_WIDTH) / 2;
    ballX = WIDTH / 2;
    ballY = HEIGHT - 2;
}

void draw_board() {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddleX && j < paddleX + PADDLE_WIDTH)
                printf("="); // Paddle
            else
                printf("%c", board[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d Lives: %d\n", score, lives);
}

void update_ball() {
    if (ballX + ballDirX >= WIDTH || ballX + ballDirX < 0) {
        ballDirX = -ballDirX; // Bounce off walls
    }
    
    if (ballY + ballDirY < 0) {
        ballDirY = -ballDirY; // Bounce off top
    } 
    else if (ballY + ballDirY >= HEIGHT) {
        if (ballX >= paddleX && ballX < paddleX + PADDLE_WIDTH) {
            ballDirY = -ballDirY; // Bounce off paddle
        } else {
            lives--; // Ball fell beyond paddle
            if (lives <= 0) {
                gameRunning = 0; // Game over
            }
            ballX = WIDTH / 2;
            ballY = HEIGHT - 2; // Reset ball position
        }
    }

    if (board[ballY + ballDirY][ballX + ballDirX] == '#') {
        board[ballY + ballDirY][ballX + ballDirX] = ' '; // Remove brick
        ballDirY = -ballDirY; // Bounce
        score += 10; // Update score
    }

    ballX += ballDirX;
    ballY += ballDirY;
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

void move_paddle(int direction) {
    if ((direction == -1 && paddleX > 0) || (direction == 1 && paddleX + PADDLE_WIDTH < WIDTH)) {
        paddleX += direction;
    }
}

void signal_handler(int signal) {
    gameRunning = 0; // Terminate game on Ctrl+C
}

int main() {
    signal(SIGINT, signal_handler);
    init_board();

    while (gameRunning) {
        draw_board();
        update_ball();
        
        if (kbhit()) {
            char c = getchar();
            if (c == 'a') move_paddle(-1);
            if (c == 'd') move_paddle(1);
        }
        usleep(200000); // Control game speed
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}