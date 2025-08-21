//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

struct Ball {
    int x, y;
    int dir_x, dir_y;
};

struct Paddle {
    int x;
};

struct Brick {
    int x, y;
    int isAlive;
};

void init_game(struct Ball *ball, struct Paddle *paddle, struct Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT - 3;
    ball->dir_x = 1;
    ball->dir_y = -1;

    paddle->x = WIDTH / 2 - PADDLE_SIZE / 2;

    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            bricks[i][j] = (struct Brick){ j * 4 + 1, i + 1, 1 };
}

void draw(struct Ball *ball, struct Paddle *paddle, struct Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) putchar('#');  // Draw top wall

    for (int i = 0; i < HEIGHT; i++) {
        putchar('#'); // Left wall
        for (int j = 0; j < WIDTH; j++) {
            if (ball->x == j && ball->y == i)
                putchar('O'); // Ball
            else if (i == HEIGHT - 1 && j >= paddle->x && j < paddle->x + PADDLE_SIZE)
                putchar('='); // Paddle
            else {
                int foundBrick = 0;
                for (int k = 0; k < BRICK_ROWS; k++)
                    if (bricks[k][(j - 1) / 4].isAlive && bricks[k][(j - 1) / 4].y == i) {
                        putchar('X'); // Brick
                        foundBrick = 1;
                        break;
                    }
                if (!foundBrick)
                    putchar(' '); // Empty space
            }
        }
        putchar('#'); // Right wall
        putchar('\n');
    }

    for (int i = 0; i < WIDTH + 2; i++) putchar('#');  // Draw bottom wall
    fflush(stdout);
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
    
    int c = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update(struct Ball *ball, struct Paddle *paddle, struct Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    if (ball->x <= 0 || ball->x >= WIDTH - 1) ball->dir_x = -ball->dir_x;
    if (ball->y <= 0) ball->dir_y = -ball->dir_y;
    
    if (ball->y >= HEIGHT - 1) {
        printf("Game Over! The ball fell out.\n");
        exit(0);
    }

    if (ball->y == HEIGHT - 2 && (ball->x >= paddle->x && ball->x < paddle->x + PADDLE_SIZE)) {
        ball->dir_y = -ball->dir_y;
    }

    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            if (bricks[i][j].isAlive && ball->x >= bricks[i][j].x && ball->x < bricks[i][j].x + 3 &&
                ball->y == bricks[i][j].y) {
                bricks[i][j].isAlive = 0;
                ball->dir_y = -ball->dir_y;
            }
}

void move_paddle(struct Paddle *paddle, int direction) {
    if (direction == -1 && paddle->x > 0)
        paddle->x--;
    else if (direction == 1 && paddle->x + PADDLE_SIZE < WIDTH)
        paddle->x++;
}

int main() {
    struct Ball ball;
    struct Paddle paddle;
    struct Brick bricks[BRICK_ROWS][BRICK_COLS];
    init_game(&ball, &paddle, bricks);

    while (1) {
        draw(&ball, &paddle, bricks);
        if (kbhit()) {
            char c = getchar();
            if (c == 'a') move_paddle(&paddle, -1);
            else if (c == 'd') move_paddle(&paddle, 1);
            else if (c == 'q') break; // Quit game
        }
        update(&ball, &paddle, bricks);
        usleep(80000);
    }

    return 0;
}