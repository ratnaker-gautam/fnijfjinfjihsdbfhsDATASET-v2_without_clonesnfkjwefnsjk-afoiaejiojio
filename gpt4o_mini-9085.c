//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: calm
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int isAlive;
} Brick;

void drawBall(Ball *ball) {
    mvaddch(ball->y, ball->x, 'O');
}

void eraseBall(Ball *ball) {
    mvaddch(ball->y, ball->x, ' ');
}

void drawPaddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(HEIGHT - 1, paddle->x + i, '=');
    }
}

void erasePaddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(HEIGHT - 1, paddle->x + i, ' ');
    }
}

void drawBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].isAlive) {
                mvaddch(bricks[i][j].y, bricks[i][j].x, '#');
            }
        }
    }
}

void eraseBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].isAlive) {
                mvaddch(bricks[i][j].y, bricks[i][j].x, ' ');
            }
        }
    }
}

void initBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].x = j * (WIDTH / BRICK_COLS);
            bricks[i][j].y = i + 2;
            bricks[i][j].isAlive = 1;
        }
    }
}

void resetGame(Ball *ball, Paddle *paddle, Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;

    initBricks(bricks);
}

void updateBall(Ball *ball, int *ballDirX, int *ballDirY) {
    ball->x += *ballDirX;
    ball->y += *ballDirY;

    // Bounce off left/right walls
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        *ballDirX = -(*ballDirX);
    }

    // Bounce off top wall
    if (ball->y <= 0) {
        *ballDirY = -(*ballDirY);
    }
}

int checkCollision(Ball *ball, Paddle *paddle) {
    if (ball->y == HEIGHT - 2 && ball->x >= paddle->x && ball->x < paddle->x + PADDLE_WIDTH) {
        return 1; // Collision with paddle
    }
    return 0;
}

int checkBrickCollision(Ball *ball, Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].isAlive && ball->x == bricks[i][j].x && ball->y == bricks[i][j].y) {
                bricks[i][j].isAlive = 0;
                return 1; // Collision with brick
            }
        }
    }
    return 0;
}

int main() {
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    
    Ball ball;
    Paddle paddle;
    Brick bricks[BRICK_ROWS][BRICK_COLS];
    
    int ballDirX = 1, ballDirY = -1;
    
    resetGame(&ball, &paddle, bricks);

    while (1) {
        clear();
        drawBricks(bricks);
        drawBall(&ball);
        drawPaddle(&paddle);
        refresh();
        
        // Ball movement
        eraseBall(&ball);
        updateBall(&ball, &ballDirX, &ballDirY);
        
        // Check for paddle collision
        if (checkCollision(&ball, &paddle)) {
            ballDirY = -ballDirY;
        } 
        
        // Check for brick collision
        if (checkBrickCollision(&ball, bricks)) {
            ballDirY = -ballDirY;
        }

        // Check if ball falls below the screen
        if (ball.y >= HEIGHT) {
            break; // End game
        }

        // Paddle movement
        int ch = getch();
        erasePaddle(&paddle);
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x++;
        }

        usleep(50000); // Control speed
    }

    endwin();
    printf("Game Over!\n");

    return 0;
}