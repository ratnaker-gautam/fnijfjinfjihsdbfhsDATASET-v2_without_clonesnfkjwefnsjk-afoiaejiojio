//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Linus Torvalds
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 2
#define NUM_BRICKS 5

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int active;
} Brick;

void init_game(WINDOW *win);
void draw_ball(Ball *ball);
void draw_paddle(Paddle *paddle);
void draw_bricks(Brick bricks[], int num_bricks);
void update_ball(Ball *ball, Paddle *paddle, Brick bricks[], int num_bricks);
int check_collision(Ball *ball, Paddle *paddle, Brick bricks[], int num_bricks);

int main() {
    srand(time(NULL));
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100);

    WINDOW *win = newwin(HEIGHT, WIDTH, 0, 0);
    box(win, 0, 0);
    refresh();

    init_game(win);

    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 2};
    Brick bricks[NUM_BRICKS];
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = (i * BRICK_WIDTH) + 1;
        bricks[i].y = 1;
        bricks[i].active = 1;
    }

    while (1) {
        clear();
        box(win, 0, 0);
        draw_ball(&ball);
        draw_paddle(&paddle);
        draw_bricks(bricks, NUM_BRICKS);

        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 1) {
            paddle.x--;
        } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH - 1) {
            paddle.x++;
        }

        update_ball(&ball, &paddle, bricks, NUM_BRICKS);
        if (ball.y >= HEIGHT) {
            mvprintw(HEIGHT / 2, WIDTH / 4, "Game Over! Press any key to exit.");
            refresh();
            getch();
            break;
        }

        refresh();
    }

    endwin();
    return 0;
}

void init_game(WINDOW *win) {
    // Initialization code can go here if needed
}

void draw_ball(Ball *ball) {
    mvprintw(ball->y, ball->x, "O");
}

void draw_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvprintw(paddle->y, paddle->x + i, "=");
    }
}

void draw_bricks(Brick bricks[], int num_bricks) {
    for (int i = 0; i < num_bricks; i++) {
        if (bricks[i].active) {
            for (int j = 0; j < BRICK_HEIGHT; j++) {
                mvprintw(bricks[i].y + j, bricks[i].x, "#####");
            }
        }
    }
}

void update_ball(Ball *ball, Paddle *paddle, Brick bricks[], int num_bricks) {
    static int dx = 1, dy = -1;
    
    ball->x += dx;
    ball->y += dy;

    // Check wall collisions
    if (ball->x <= 1 || ball->x >= WIDTH - 2) {
        dx *= -1; // Bounce off side walls
    }
    if (ball->y <= 1) {
        dy *= -1; // Bounce off top
    }

    // Check paddle collision
    if (ball->y == paddle->y - 1 && ball->x >= paddle->x && ball->x <= paddle->x + PADDLE_WIDTH) {
        dy *= -1; // Bounce off paddle
    }

    // Check brick collisions
    check_collision(ball, paddle, bricks, num_bricks);
}

int check_collision(Ball *ball, Paddle *paddle, Brick bricks[], int num_bricks) {
    for (int i = 0; i < num_bricks; i++) {
        if (bricks[i].active) {
            if (ball->y == bricks[i].y && ball->x >= bricks[i].x && ball->x < bricks[i].x + BRICK_WIDTH) {
                bricks[i].active = 0; // Brick is hit
                return 1; // Ball collides with brick
            }
        }
    }
    return 0; // No collision
}