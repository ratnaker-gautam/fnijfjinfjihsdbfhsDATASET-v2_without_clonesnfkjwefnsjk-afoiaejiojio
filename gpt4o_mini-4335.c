//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 3
#define BALL_CHAR 'O'
#define PADDLE_CHAR '='
#define BRICK_CHAR '#'

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int alive;
} Brick;

Brick bricks[5][8];
Ball ball;
Paddle paddle;
int score = 0;
int lives = 3;
int game_over = 0;

void init_bricks() {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 8; j++) {
            bricks[i][j].x = j * 5 + 1;
            bricks[i][j].y = i + 1;
            bricks[i][j].alive = 1; 
        }
    }
}

void init_ball() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 3;
    ball.dx = 1;
    ball.dy = -1;
}

void init_paddle() {
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 1;
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (y == paddle.y && x >= paddle.x && x < paddle.x + PADDLE_WIDTH) {
                printf("%c", PADDLE_CHAR);
            } else if (y == ball.y && x == ball.x) {
                printf("%c", BALL_CHAR);
            } else {
                int brick_found = 0;
                for (int i = 0; i < 5; i++) {
                    for (int j = 0; j < 8; j++) {
                        if (bricks[i][j].alive && bricks[i][j].x == x && bricks[i][j].y == y) {
                            printf("%c", BRICK_CHAR);
                            brick_found = 1;
                        }
                    }
                }
                if (!brick_found) {
                    printf(" ");
                }
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\nScore: %d | Lives: %d\n", score, lives);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int rethit;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    rethit = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return rethit == 1 ? 1 : 0;
}

void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dx *= -1;
    }
    if (ball.y <= 0) {
        ball.dy *= -1;
    }
    if (ball.y >= HEIGHT) {
        lives--;
        if (lives <= 0) {
            game_over = 1;
        } else {
            init_ball();
            init_paddle();
        }
    }

    // Collision with the paddle
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.dy *= -1;
    }

    // Collision with bricks
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 8; j++) {
            if (bricks[i][j].alive && ball.x == bricks[i][j].x && ball.y == bricks[i][j].y) {
                bricks[i][j].alive = 0;
                ball.dy *= -1;
                score += 10;
            }
        }
    }
}

void move_paddle(char direction) {
    if (direction == 'l' && paddle.x > 0) {
        paddle.x--;
    } else if (direction == 'r' && paddle.x < WIDTH - PADDLE_WIDTH) {
        paddle.x++;
    }
}

int main() {
    init_bricks();
    init_ball();
    init_paddle();

    while (!game_over) {
        draw();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' || ch == 'A') {
                move_paddle('l');
            } else if (ch == 'd' || ch == 'D') {
                move_paddle('r');
            }
        }
        update_ball();
        usleep(100000); // control the speed of the game
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}