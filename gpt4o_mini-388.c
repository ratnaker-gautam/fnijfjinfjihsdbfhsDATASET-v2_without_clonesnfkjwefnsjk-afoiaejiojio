//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_HEIGHT 2
#define BRICK_WIDTH 5
#define MAX_BRICKS 20

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y, width, height;
} Paddle;

typedef struct {
    int x, y;
} Brick;

Brick bricks[MAX_BRICKS];
int brick_count = 0;
Ball ball;
Paddle paddle;
int score = 0;

void init_game();
void draw();
void input();
void update();
int check_collision();
int kbhit();
char getch();
void game_loop();

void init_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;
    paddle.x = (WIDTH / 2) - (BRICK_WIDTH / 2);
    paddle.y = HEIGHT - 1;
    
    for (int i = 0; i < MAX_BRICKS; i++) {
        bricks[i].x = (i % (WIDTH / BRICK_WIDTH)) * BRICK_WIDTH;
        bricks[i].y = (i / (WIDTH / BRICK_WIDTH)) * BRICK_HEIGHT + 2;
        if (bricks[i].y < HEIGHT - 2) {
            brick_count++;
        }
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == paddle.y && x >= paddle.x && x < paddle.x + paddle.width) {
                printf("=");
            } else if (y == ball.y && x == ball.x) {
                printf("O");
            } else {
                int isBrick = 0;
                for (int i = 0; i < brick_count; i++) {
                    if (bricks[i].x == x && bricks[i].y == y) {
                        printf("#");
                        isBrick = 1;
                        break;
                    }
                }
                if (!isBrick) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\nScore: %d\n", score);
}

void input() {
    if (kbhit()) {
        char ch = getch();
        if (ch == 'a' && paddle.x > 0) {
            paddle.x -= 2;
        } else if (ch == 'd' && paddle.x < WIDTH - BRICK_WIDTH) {
            paddle.x += 2;
        }
    }
}

void update() {
    ball.x += 1; // Ball moves to the right
    ball.y -= 1; // Ball moves up
    
    if (ball.x >= WIDTH) ball.x = 0; // Wrap around
    if (ball.x < 0) ball.x = WIDTH - 1; // Wrap around
    
    if (ball.y < 0 || (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + paddle.width)) {
        ball.y = paddle.y - 1; // Bounce off paddle
    } else if (ball.y >= HEIGHT) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
}

int check_collision() {
    for (int i = 0; i < brick_count; i++) {
        if (bricks[i].x == ball.x && bricks[i].y == ball.y) {
            // Remove brick and increase score
            bricks[i] = bricks[--brick_count];
            score += 10;
            return 1;
        }
    }
    return 0;
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

char getch() {
    return getchar();
}

void game_loop() {
    draw();
    input();
    update();
    if (check_collision()) {
        // Handle potential ball bounce logic here if needed
    }
    
    usleep(100000);
    game_loop(); // Recursive call
}

int main() {
    init_game();
    game_loop();
    return 0;
}