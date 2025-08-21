//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: systematic
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_BALL_SPEED 1

typedef struct {
    int x, y;
    int dir_x, dir_y; // direction of the ball
} Ball;

typedef struct {
    int x, y;
    int width;
} Paddle;

typedef struct {
    int x, y;
    int active; // active means the brick is present
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[6][10]; // 6 rows and 10 columns of bricks
int running = 1;
int score = 0;

void init();
void draw();
void input();
void update();
void cleanup();
void reset_ball();

int main() {
    init();

    while (running) {
        draw();
        input();
        update();
        usleep(30000); // Sleep for a short period to control game speed
    }

    cleanup();
    return 0;
}

void init() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);

    // Initialize ball
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dir_x = (rand() % 2 == 0) ? 1 : -1;
    ball.dir_y = -1;

    // Initialize paddle
    paddle.x = WIDTH / 2 - 2;
    paddle.y = HEIGHT - 1;
    paddle.width = 5;

    // Initialize bricks
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 10; j++) {
            bricks[i][j].x = j * 4 + 1;
            bricks[i][j].y = i + 1;
            bricks[i][j].active = 1; // Set brick as active
        }
    }
}

void draw() {
    clear();
    mvprintw(0, 0, "Score: %d", score);

    // Draw ball
    mvaddch(ball.y, ball.x, 'O');

    // Draw paddle
    for (int i = 0; i < paddle.width; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }

    // Draw bricks
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 10; j++) {
            if (bricks[i][j].active) {
                mvaddch(bricks[i][j].y, bricks[i][j].x, '#');
            }
        }
    }

    refresh();
}

void input() {
    int ch = getch();
    switch (ch) {
        case KEY_LEFT:
            if (paddle.x > 0) paddle.x--;
            break;
        case KEY_RIGHT:
            if (paddle.x + paddle.width < WIDTH) paddle.x++;
            break;
        case 'q':
            running = 0;
            break;
    }
}

void update() {
    // Move the ball
    ball.x += ball.dir_x;
    ball.y += ball.dir_y;

    // Ball collision with walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dir_x *= -1; // Reverse direction
    }
    if (ball.y <= 0) {
        ball.dir_y *= -1; // Reverse direction
    }
    if (ball.y >= HEIGHT) {
        running = 0; // Game over
    }

    // Ball collision with paddle
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + paddle.width) {
        ball.dir_y *= -1; // Bounce up
    }

    // Ball collision with bricks
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 10; j++) {
            if (bricks[i][j].active && ball.y == bricks[i][j].y && 
                ball.x >= bricks[i][j].x && ball.x < bricks[i][j].x + 4) {
                bricks[i][j].active = 0; // Hit a brick
                ball.dir_y *= -1; // Bounce back
                score += 10; // Increase score
            }
        }
    }
}

void cleanup() {
    endwin();
    printf("Game Over! Your score was: %d\n", score);
}