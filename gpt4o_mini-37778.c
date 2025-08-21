//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 1
#define PADDLE_SHIFTS 5

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
    int length;
} Paddle;

char field[HEIGHT][WIDTH];

void initializeField() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == HEIGHT - 1) {
                field[i][j] = ' ';
            } else {
                field[i][j] = ' ';
            }
        }
    }
}

void drawField(Ball ball, Paddle paddle) {
    system("clear"); // Clear the screen

    // Draw the ball
    field[ball.y][ball.x] = 'O';
    
    // Draw the paddle
    for (int i = 0; i < paddle.length; ++i) {
        if (paddle.x + i < WIDTH) {
            field[paddle.y][paddle.x + i] = '=';
        }
    }

    // Print the field
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            putchar(field[i][j]);
        }
        putchar('\n');
    }
}

int kbhit() {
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

void updateBall(Ball* ball, Paddle* paddle) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Bounce off walls
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->dx = -ball->dx;
    }
    if (ball->y <= 0) {
        ball->dy = -ball->dy;
    }

    // Bounce off the paddle
    if (ball->y >= HEIGHT - 2 && ball->x >= paddle->x && ball->x < paddle->x + paddle->length) {
        ball->dy = -ball->dy;
    }
    // Reset if the ball goes below the paddle
    if (ball->y >= HEIGHT) {
        ball->y = HEIGHT / 2;
        ball->x = WIDTH / 2;
    }
}

void changePaddleShape(Paddle* paddle) {
    paddle->length += (rand() % (PADDLE_SHIFTS * 2 + 1)) - PADDLE_SHIFTS; 
    if (paddle->length < 3) paddle->length = 3; // Minimum length
    if (paddle->length > WIDTH) paddle->length = WIDTH; // Maximum length
}

int main() {
    srand(time(NULL));
    
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
    Paddle paddle = {WIDTH / 2 - 2, HEIGHT - 1, 5};

    initializeField();

    while (1) {
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                paddle.x = (paddle.x > 1) ? paddle.x - 1 : paddle.x;
            } else if (ch == 'd') {
                paddle.x = (paddle.x < WIDTH - paddle.length - 1) ? paddle.x + 1 : paddle.x;
            } else if (ch == 'q') {
                break; // Quit on 'q'
            }
        }

        updateBall(&ball, &paddle);
        changePaddleShape(&paddle);
        drawField(ball, paddle);
        usleep(100000); // Delay for game speed
    }
    return 0;
}