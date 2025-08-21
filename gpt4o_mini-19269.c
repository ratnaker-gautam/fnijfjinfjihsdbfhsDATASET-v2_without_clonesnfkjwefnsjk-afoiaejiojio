//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define PADDLE_WIDTH 7

char screen[HEIGHT][WIDTH + 1];
int ballX, ballY, ballDirX, ballDirY;
int paddleX;

void init_game();
void draw();
void input();
void update();
void setcursor(int x, int y);
int kbhit();
char getch();
void game_over();

int main() {
    init_game();
    
    while (1) {
        draw();
        input();
        update();
        usleep(100000); // Control the speed of the game
    }

    return 0;
}

void init_game() {
    // Initialize the ball, paddle and screen
    ballX = WIDTH / 2;
    ballY = HEIGHT - 2;
    ballDirX = 1;
    ballDirY = -1;
    paddleX = (WIDTH - PADDLE_WIDTH) / 2;

    // Initialize bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            screen[i + 2][j * 4 + 2] = '#';
        }
    }
}

void draw() {
    // Clear the screen
    printf("\033[H\033[J");
    
    // Draw the screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == ballY && x == ballX) {
                printf("O");
            } else if (y == HEIGHT - 1 && x >= paddleX && x < paddleX + PADDLE_WIDTH) {
                printf("=");
            } else {
                printf("%c", screen[y][x]);
            }
        }
        printf("\n");
    }
}

void input() {
    if (kbhit()) {
        char ch = getch();
        if (ch == 'a' && paddleX > 0) {
            paddleX--;
        } else if (ch == 'd' && paddleX < WIDTH - PADDLE_WIDTH) {
            paddleX++;
        } else if (ch == 'q') {
            exit(0); // Quit the game
        }
    }
}

void update() {
    ballX += ballDirX;
    ballY += ballDirY;

    // Ball collision with walls
    if (ballX <= 0 || ballX >= WIDTH - 1) {
        ballDirX = -ballDirX;
    }
    if (ballY <= 0) {
        ballDirY = -ballDirY;
    }
    
    // Ball collision with paddle
    if (ballY == HEIGHT - 2 && ballX >= paddleX && ballX < paddleX + PADDLE_WIDTH) {
        ballDirY = -ballDirY;
    }

    // Ball collision with bricks
    if (ballY < HEIGHT - 2) {
        if (screen[ballY][ballX] == '#') {
            screen[ballY][ballX] = ' ';
            ballDirY = -ballDirY;
        }
    }

    // Check for game over if ball falls below the paddle
    if (ballY >= HEIGHT) {
        game_over();
    }
}

void setcursor(int x, int y) {
    printf("\033[%d;%dH", y + 1, x + 1);
}

int kbhit() {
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

char getch() {
    return getchar();
}

void game_over() {
    printf("\nGame Over!\n");
    exit(0);
}