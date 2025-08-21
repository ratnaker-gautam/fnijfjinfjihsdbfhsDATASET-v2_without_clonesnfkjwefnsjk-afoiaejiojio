//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_WIDTH 5
#define BRICK_WIDTH 3
#define BRICK_HEIGHT 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

char screen[HEIGHT][WIDTH + 1];
char bricks[HEIGHT / 2][WIDTH / 2];

void setup() {
    // Initialize bricks
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            bricks[i][j] = (j % 2 == 0) ? '#' : ' ';
        }
    }

    // Initialize screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';
    }
}

void draw(Ball ball, Paddle paddle) {
    // Clear screen
    printf("\033[H\033[J");
    
    // Draw bricks
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            if (bricks[i][j] == '#') {
                screen[i + 1][j * 2] = '#';
                screen[i + 1][j * 2 + 1] = '#';
            }
        }
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle.x + i < WIDTH) {
            screen[HEIGHT - 1][paddle.x + i] = '=';
        }
    }

    // Draw ball
    screen[ball.y][ball.x] = 'O';

    // Display screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

bool kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    bool pressed = fcntl(STDIN_FILENO, F_GETFL) & O_NONBLOCK;
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return pressed;
}

char getch() {
    char ch;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void gameLoop() {
    Ball ball = {WIDTH / 2, HEIGHT - 3};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    int ballDirectionX = 1, ballDirectionY = -1;

    while (true) {
        draw(ball, paddle);
        
        usleep(50000);

        ball.x += ballDirectionX;
        ball.y += ballDirectionY;

        if (ball.x <= 0 || ball.x >= WIDTH - 1) ballDirectionX *= -1;
        if (ball.y <= 0) ballDirectionY *= -1;

        // Paddle collision
        if (ball.y == HEIGHT - 2 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
            ballDirectionY *= -1;
            ball.y = HEIGHT - 3; // Reset ball position above paddle
        }

        // Game over condition
        if (ball.y >= HEIGHT) {
            printf("GAME OVER!\n");
            break;
        }

        // Move paddle
        if (kbhit()) {
            char c = getch();
            if (c == 'a' && paddle.x > 0) paddle.x--;
            if (c == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;
            if (c == 'q') break; // Quit game
        }
    }
}

int main() {
    setup();
    gameLoop();
    return 0;
}