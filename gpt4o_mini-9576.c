//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PADDLE_CHAR '='
#define BALL_CHAR 'O'
#define BRICK_CHAR '#'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x;
} Paddle;

typedef struct {
    int x, y;
} Brick;

int bricks[WIDTH][HEIGHT] = {0};
Ball ball;
Paddle paddle;

void setup() {
    paddle.x = WIDTH / 2 - 1;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;

    for (int i = 0; i < WIDTH; i++) {
        if (i % 2 == 0) {
            bricks[i][0] = 1; // Making bricks in the first row
        }
    }
}

void draw() {
    system("clear");
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            if (j == HEIGHT - 1 && i >= paddle.x && i < paddle.x + 3)
                putchar(PADDLE_CHAR); // Draw paddle
            else if (bricks[i][j]) 
                putchar(BRICK_CHAR); // Draw bricks
            else if (i == ball.x && j == ball.y) 
                putchar(BALL_CHAR); // Draw ball
            else 
                putchar(EMPTY_CHAR); // Draw empty space
        }
        putchar('\n');
    }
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

void input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle.x > 0) paddle.x--;
        else if (c == 'd' && paddle.x < WIDTH - 3) paddle.x++;
    }
}

void update_ball() {
    ball.y--;
    if (ball.y < 0) ball.y = HEIGHT - 1; // Reset ball position
    if (ball.x < 0 || ball.x >= WIDTH || (ball.y == HEIGHT - 1 && (ball.x >= paddle.x && ball.x < paddle.x + 3))) {
        ball.y = HEIGHT - 2; // Bounce ball down
    } else if (ball.y == HEIGHT - 1) {
        printf("Game Over!\n");
        exit(0);
    }

    // Simple brick collision detection
    if (bricks[ball.x][ball.y]) {
        bricks[ball.x][ball.y] = 0; // Remove the brick
        ball.y = HEIGHT - 3; // Make the ball bounce up
    }
}

int main() {
    setup();
    while (1) {
        draw();
        input();
        update_ball();
        usleep(100000);
    }
    return 0;
}