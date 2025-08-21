//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: genius
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define PADDLE_Y 19
#define BALL_SYMBOL 'o'
#define BRICK_SYMBOL '#'
#define EMPTY_SYMBOL ' '

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int width, height;
} Brick;

Brick bricks[10][4];
Ball ball;
Paddle paddle;
int score = 0;

void initialize();
void draw();
void update();
void handleInput();
void setupBricks();
int checkCollision();
void cleanUp();

int main() {
    initialize();
    setupBricks();
    
    while (1) {
        draw();
        handleInput();
        update();
        if (checkCollision() == -1) break;
        usleep(100000);
    }

    cleanUp();
    return 0;
}

void initialize() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    
    // Initialize paddle
    paddle.x = (WIDTH / 2) - (PADDLE_WIDTH / 2);
    paddle.y = PADDLE_Y;

    // Initialize ball
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;

    // Set up random seed
    srand(time(NULL));
}

void setupBricks() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 4; j++) {
            bricks[i][j].x = i * 4 + 1;
            bricks[i][j].y = j + 1;
            bricks[i][j].width = 3;
            bricks[i][j].height = 1;
        }
    }
}

void draw() {
    clear();
    
    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(PADDLE_Y, paddle.x + i, '-');
    }

    // Draw ball
    mvaddch(ball.y, ball.x, BALL_SYMBOL);

    // Draw bricks
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 4; j++) {
            if (bricks[i][j].width && bricks[i][j].height) {
                mvaddch(bricks[i][j].y, bricks[i][j].x, BRICK_SYMBOL);
            }
        }
    }

    // Draw score
    mvprintw(0, 0, "Score: %d", score);
    
    refresh();
}

void update() {
    // Update ball position
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Bounce off walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) ball.dx *= -1;
    if (ball.y <= 0) ball.dy *= -1;

    // Check for collision with paddle
    if (ball.y == PADDLE_Y && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.dy *= -1;
    }

    // Check for collision with bricks
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 4; j++) {
            if (bricks[i][j].width != 0 && bricks[i][j].height != 0) {
                if (ball.y == bricks[i][j].y && ball.x >= bricks[i][j].x && ball.x < (bricks[i][j].x + bricks[i][j].width)) {
                    ball.dy *= -1;
                    bricks[i][j].width = 0; // Remove brick
                    bricks[i][j].height = 0; // Remove brick
                    score += 10;
                }
            }
        }
    }

    // Game over if ball falls off
    if (ball.y >= HEIGHT) {
        mvprintw(HEIGHT / 2, (WIDTH / 2) - 5, "Game Over! Final Score: %d", score);
        refresh();
        usleep(2000000);
        exit(0);
    }
}

void handleInput() {
    int ch = getch();
    if (ch == KEY_LEFT && paddle.x > 0) paddle.x--;
    if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;
}

int checkCollision() {
    return 0; // No specific end condition, game continues until interrupted
}

void cleanUp() {
    endwin();
}