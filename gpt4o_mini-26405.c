//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: grateful
// Breakout Clone in C using ncurses
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_WIDTH 4
#define BRICK_HEIGHT 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, is_alive;
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[10][5];
int score = 0;
int lives = 3;
int game_over = 0;

void init_game() {
    // Initialize the ball, paddle, bricks
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;
    
    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = HEIGHT - 1;

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 5; j++) {
            bricks[i][j].x = i * BRICK_WIDTH;
            bricks[i][j].y = j;
            bricks[i][j].is_alive = 1;  // Brick is alive
        }
    }
}

void draw_ball() {
    mvaddch(ball.y, ball.x, 'O');
}

void draw_paddle() {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }
}

void draw_bricks() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 5; j++) {
            if (bricks[i][j].is_alive) {
                mvprintw(bricks[i][j].y, bricks[i][j].x, "==  ");
            }
        }
    }
}

void update_game() {
    int ch;
    timeout(0);  // Non-blocking input
    ch = getch();

    if (ch == 'a' && paddle.x > 0) {
        paddle.x--;
    } else if (ch == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) {
        paddle.x++;
    }

    ball.y--;
    ball.x++;

    // Ball collision with walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.x = (ball.x <= 0) ? 1 : WIDTH - 2;
    }
    if (ball.y <= 0) {
        ball.y = 1;
    }

    // Ball collision with paddle
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.y = paddle.y - 1;  // Bounce back
        score += 10;
    }

    // Ball collision with bricks
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 5; j++) {
            if (bricks[i][j].is_alive &&
                ball.x >= bricks[i][j].x && ball.x < bricks[i][j].x + BRICK_WIDTH &&
                ball.y == bricks[i][j].y) {
                bricks[i][j].is_alive = 0;  // Destroy the brick
                ball.y = bricks[i][j].y + 1;
                score += 20;
            }
        }
    }

    // Check if the ball falls below the paddle
    if (ball.y >= HEIGHT) {
        lives--;
        if (lives <= 0) {
            game_over = 1;
        } else {
            ball.x = WIDTH / 2;
            ball.y = HEIGHT - 2;
        }
    }
}

void display_status() {
    mvprintw(0, 0, "Score: %d Lives: %d", score, lives);
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(100);
    init_game();

    while (!game_over) {
        clear();
        draw_bricks();
        draw_paddle();
        draw_ball();
        display_status();
        update_game();
        refresh();
    }

    endwin();
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}