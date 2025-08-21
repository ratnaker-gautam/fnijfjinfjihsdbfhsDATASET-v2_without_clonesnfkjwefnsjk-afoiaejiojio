//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: invasive
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_WIDTH 6
#define MAX_BRICKS 70

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int width;
} Paddle;

typedef struct {
    int x, y;
    int exists;
} Brick;

void initGame(Ball *ball, Paddle *paddle, Brick bricks[], int *brickCount) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT - 3;
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle->y = HEIGHT - 1;
    
    *brickCount = 0;
    for (int i = 1; i < HEIGHT / 2; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            if (*brickCount < MAX_BRICKS) {
                bricks[*brickCount].x = j;
                bricks[*brickCount].y = i;
                bricks[*brickCount].exists = 1;
                (*brickCount)++;
            }
        }
    }
}

void drawBorders() {
    for (int i = 0; i < WIDTH; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT, i, "#");
    }
    for (int i = 0; i <= HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH - 1, "#");
    }
}

void drawBall(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

void drawPaddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, "======");
}

void drawBricks(Brick bricks[], int brickCount) {
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].exists) {
            mvprintw(bricks[i].y, bricks[i].x, "XX");
        }
    }
}

int checkCollision(Ball *ball, Paddle paddle, Brick bricks[], int brickCount) {
    // Check brick collision
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].exists && 
            ball->y == bricks[i].y && 
            ball->x >= bricks[i].x && 
            ball->x <= bricks[i].x + 1) {
            bricks[i].exists = 0;
            return 1; // Brick collided
        }
    }
    
    // Check paddle collision
    if (ball->y == paddle.y - 1 && 
        ball->x >= paddle.x && 
        ball->x <= paddle.x + paddle.width) {
        return 2; // Paddle collided
    }
    
    return 0; // No collision
}

int main() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100); // 100 ms delay for input
    srand(time(NULL));
    
    Ball ball;
    Paddle paddle;
    Brick bricks[MAX_BRICKS];
    int brickCount = 0;
    initGame(&ball, &paddle, bricks, &brickCount);
    
    int dx = 1, dy = -1; // Ball direction
    while (1) {
        clear();
        drawBorders();
        drawBricks(bricks, brickCount);
        drawBall(ball);
        drawPaddle(paddle);
        refresh();
        
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 1) {
            paddle.x -= 2;
        }
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH - 1) {
            paddle.x += 2;
        }
        
        ball.x += dx;
        ball.y += dy;
        
        if (ball.x >= WIDTH - 1 || ball.x < 1) {
            dx = -dx; // Bounce off the walls
        }
        if (ball.y < 1) {
            dy = -dy; // Bounce off the top
        }
        if (ball.y > HEIGHT) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "GAME OVER");
            refresh();
            break;
        }
        
        int collision = checkCollision(&ball, paddle, bricks, brickCount);
        if (collision == 1) {
            dy = -dy; // Bounce off brick
        } else if (collision == 2) {
            dy = -dy; // Bounce off paddle
        }
    }
    
    getch();
    endwin();
    return 0;
}