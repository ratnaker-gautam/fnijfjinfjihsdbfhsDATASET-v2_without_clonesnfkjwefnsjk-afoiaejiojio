//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Ken Thompson
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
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
} Brick;

void init_game(Ball* ball, Paddle* paddle, Brick bricks[], int* brick_count);
void draw(Ball* ball, Paddle* paddle, Brick bricks[], int brick_count);
void update_ball(Ball* ball, Paddle* paddle, Brick bricks[], int* brick_count);
void check_collision(Ball* ball, Paddle* paddle, Brick bricks[], int* brick_count);

int main() {
    Ball ball;
    Paddle paddle;
    Brick bricks[50];
    int brick_count;
    int ch;

    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    srand(time(0));

    init_game(&ball, &paddle, bricks, &brick_count);

    while (1) {
        clear();
        draw(&ball, &paddle, bricks, brick_count);
        refresh();

        update_ball(&ball, &paddle, bricks, &brick_count);
        check_collision(&ball, &paddle, bricks, &brick_count);

        ch = getch();
        if (ch == 'q') break;
        if (ch == KEY_LEFT && paddle.x > 0) paddle.x--;
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;

        usleep(100000); // sleep for a while to create game speed
    }

    endwin();
    return 0;
}

void init_game(Ball* ball, Paddle* paddle, Brick bricks[], int* brick_count) {
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle->y = HEIGHT - 1;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = 1;
    ball->dy = -1;

    *brick_count = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < WIDTH / 5; j++) {
            bricks[*brick_count].x = j * 5;
            bricks[*brick_count].y = i;
            (*brick_count)++;
        }
    }
}

void draw(Ball* ball, Paddle* paddle, Brick bricks[], int brick_count) {
    mvaddch(ball->y, ball->x, BALL_CHAR);
    mvhline(paddle->y, paddle->x, PADDLE_CHAR, PADDLE_WIDTH);
    
    for (int i = 0; i < brick_count; i++) {
        mvaddch(bricks[i].y, bricks[i].x, BRICK_CHAR);
    }
}

void update_ball(Ball* ball, Paddle* paddle, Brick bricks[], int* brick_count) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x <= 0 || ball->x >= WIDTH - 1) ball->dx *= -1;
    if (ball->y <= 0) ball->dy *= -1;
}

void check_collision(Ball* ball, Paddle* paddle, Brick bricks[], int* brick_count) {
    if (ball->y == paddle->y - 1 && ball->x >= paddle->x && ball->x < paddle->x + PADDLE_WIDTH) {
        ball->dy *= -1;
    } else if (ball->y == HEIGHT) {
        // Game Over Logic - Restart game or exit
        mvprintw(HEIGHT / 2, (WIDTH / 2) - 5, "GAME OVER!");
        refresh();
        getch();
        exit(0);
    }

    for (int i = 0; i < *brick_count; i++) {
        if (ball->y == bricks[i].y && ball->x == bricks[i].x) {
            ball->dy *= -1;
            bricks[i].x = -1;  // mark brick as "broken"
            (*brick_count)--;
            break;
        }
    }
}