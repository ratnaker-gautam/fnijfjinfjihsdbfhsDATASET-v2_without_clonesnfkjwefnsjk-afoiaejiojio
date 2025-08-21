//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: future-proof
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_CHAR 'O'
#define BRICK_CHAR '#'
#define PADDLE_CHAR '-'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init_game(Ball* ball, Paddle* paddle) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    paddle->x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle->y = HEIGHT - 1;
}

void draw_borders() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '#');
        mvaddch(HEIGHT - 1, i, '#');
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvaddch(i, 0, '#');
        mvaddch(i, WIDTH - 1, '#');
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, BALL_CHAR);
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, PADDLE_CHAR);
    }
}

void draw_bricks(int bricks[HEIGHT / 2][WIDTH]) {
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            if (bricks[i][j]) {
                mvaddch(i + 1, j, BRICK_CHAR);
            }
        }
    }
}

void update_ball(Ball* ball, int* ball_dx, int* ball_dy, Paddle paddle, int bricks[HEIGHT / 2][WIDTH]) {
    ball->x += *ball_dx;
    ball->y += *ball_dy;

    // Ball collision with walls
    if (ball->x <= 1 || ball->x >= WIDTH - 2) {
        *ball_dx *= -1; // Bounce
    }
    if (ball->y <= 0) {
        *ball_dy *= -1; // Bounce
    }

    // Ball collision with brick
    if (ball->y > 0 && ball->y < (HEIGHT / 2 + 1) && bricks[ball->y - 1][ball->x]) {
        brick_collision(ball, ball_dx, ball_dy, bricks);
    }

    // Ball collision with paddle
    if (ball->y == paddle.y - 1 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        *ball_dy *= -1; // Bounce
    }

    // Ball falls below paddle
    if (ball->y >= HEIGHT) {
        // Game over logic could go here
        mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
        refresh();
        getch();
        exit(0);
    }
}

void brick_collision(Ball* ball, int* ball_dx, int* ball_dy, int bricks[HEIGHT / 2][WIDTH]) {
    bricks[ball->y - 1][ball->x] = 0; // Remove brick
    *ball_dy *= -1; // Bounce
}

int main() {
    initscr(); // Initializing ncurses
    noecho(); // Disable echoing of typed characters
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable function keys to be captured

    Ball ball;
    Paddle paddle;
    int bricks[HEIGHT / 2][WIDTH] = {0};
    int ball_dx = 1, ball_dy = 1;

    srand(time(NULL));
    
    // Initialize bricks
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            bricks[i][j] = 1; // Fill with bricks
        }
    }

    init_game(&ball, &paddle);
    
    while (1) {
        clear(); // Clear the screen
        draw_borders();
        draw_bricks(bricks);
        draw_ball(ball);
        draw_paddle(paddle);
        refresh(); // Update the screen

        update_ball(&ball, &ball_dx, &ball_dy, paddle, bricks);

        // Handle user input for paddle movement
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 1) {
            paddle.x--;
        } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH - 1) {
            paddle.x++;
        }

        napms(50); // Sleep for a short period to control game speed
    }

    endwin(); // End ncurses mode
    return 0;
}