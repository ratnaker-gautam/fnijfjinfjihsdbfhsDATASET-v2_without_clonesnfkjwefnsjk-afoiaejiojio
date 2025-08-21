//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_WIDTH 10
#define BALL_SPEED 1

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init();
void draw(Ball *ball, Paddle *paddle, char bricks[HEIGHT][WIDTH], int score);
void update_ball(Ball *ball, Paddle *paddle, char bricks[HEIGHT][WIDTH]);
void update_paddle(Paddle *paddle);
int check_collision(Ball *ball, Paddle *paddle, char bricks[HEIGHT][WIDTH]);
void create_bricks(char bricks[HEIGHT][WIDTH]);
void free_bricks(char bricks[HEIGHT][WIDTH]);

int main() {
    Ball ball = { WIDTH / 2, HEIGHT - 2, BALL_SPEED, -BALL_SPEED };
    Paddle paddle = { WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1 };
    char bricks[HEIGHT][WIDTH];
    int score = 0;
    int game_running = 1;

    init();
    create_bricks(bricks);

    while (game_running) {
        clear();
        update_ball(&ball, &paddle, bricks);
        update_paddle(&paddle);
        game_running = check_collision(&ball, &paddle, bricks);

        draw(&ball, &paddle, bricks, score);
        refresh();
        usleep(100000);
    }

    free_bricks(bricks);
    endwin();
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}

void init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);
}

void draw(Ball *ball, Paddle *paddle, char bricks[HEIGHT][WIDTH], int score) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bricks[i][j] == 'X') {
                mvprintw(i, j, "X");
            }
        }
    }
    mvprintw(ball->y, ball->x, "O");
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvprintw(paddle->y, paddle->x + i, "=");
    }
    mvprintw(HEIGHT, 0, "Score: %d", score);
}

void update_ball(Ball *ball, Paddle *paddle, char bricks[HEIGHT][WIDTH]) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->dx = -ball->dx;
    }
    if (ball->y <= 0) {
        ball->dy = -ball->dy;
    }
    if (ball->y >= HEIGHT) {
        ball->dy = 0;
        ball->dx = 0;
    }

    // Collision with bricks
    if (bricks[ball->y][ball->x] == 'X') {
        bricks[ball->y][ball->x] = ' ';
        ball->dy = -ball->dy;
    }
}

void update_paddle(Paddle *paddle) {
    int ch = getch();
    if (ch == KEY_LEFT && paddle->x > 0) {
        paddle->x--;
    } else if (ch == KEY_RIGHT && paddle->x < WIDTH - PADDLE_WIDTH) {
        paddle->x++;
    }
}

int check_collision(Ball *ball, Paddle *paddle, char bricks[HEIGHT][WIDTH]) {
    if (ball->y == paddle->y - 1 && ball->x >= paddle->x && ball->x < paddle->x + PADDLE_WIDTH) {
        ball->dy = -ball->dy;
        return 1;
    }
    return ball->y < HEIGHT;  // Game continues unless the ball exceeds height
}

void create_bricks(char bricks[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            bricks[i][j] = (i < 5 && j % 2 == 0) ? 'X' : ' ';
        }
    }
}

void free_bricks(char bricks[HEIGHT][WIDTH]) {
    // In this case, we don't have dynamic allocation, but this is here for cleanliness.
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            bricks[i][j] = ' ';  // Clear bricks
        }
    }
}