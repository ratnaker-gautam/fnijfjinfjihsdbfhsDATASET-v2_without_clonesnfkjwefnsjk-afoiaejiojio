//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: beginner-friendly
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 8
#define BALL_CHAR 'O'
#define PADDLE_CHAR '='
#define BRICK_CHAR '#'

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize_game(Ball* ball, Paddle* paddle);
void draw_game(Ball ball, Paddle paddle, int bricks[HEIGHT][WIDTH]);
void move_ball(Ball* ball, Paddle paddle, int bricks[HEIGHT][WIDTH], int* score);
int check_collision(Ball* ball, Paddle paddle, int bricks[HEIGHT][WIDTH]);
void update_bricks(int bricks[HEIGHT][WIDTH]);
int game_over(int bricks[HEIGHT][WIDTH]);

int main() {
    initscr();              // Start curses mode
    noecho();               // Do not echo pressed keys
    cbreak();              // Disable line buffering
    keypad(stdscr, TRUE);  // Enable function keys
    curs_set(FALSE);       // Hide the cursor

    srand(time(0));        // Seed random number generator

    Ball ball;
    Paddle paddle;
    int bricks[HEIGHT][WIDTH];
    int score = 0;

    initialize_game(&ball, &paddle);
    update_bricks(bricks);

    while (!game_over(bricks)) {
        draw_game(ball, paddle, bricks);
        move_ball(&ball, paddle, bricks, &score);
        napms(50);  // Control game speed
    }

    mvprintw(HEIGHT / 2, (WIDTH - 20) / 2, "Game Over! Your Score: %d", score);
    refresh();
    getch();  // Wait for user input

    endwin();  // End curses mode
    return 0;
}

void initialize_game(Ball* ball, Paddle* paddle) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dirX = 1;  // Initial direction to the right
    ball->dirY = 1;  // Initial direction downwards

    paddle->x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle->y = HEIGHT - 1;  // Paddle at the bottom
}

void draw_game(Ball ball, Paddle paddle, int bricks[HEIGHT][WIDTH]) {
    clear();  // Clear the screen

    // Draw bricks
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bricks[i][j] == 1) {
                mvaddch(i, j, BRICK_CHAR);
            }
        }
    }

    // Draw ball
    mvaddch(ball.y, ball.x, BALL_CHAR);

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, PADDLE_CHAR);
    }

    refresh();  // Refresh the screen to show changes
}

void move_ball(Ball* ball, Paddle paddle, int bricks[HEIGHT][WIDTH], int* score) {
    // Update ball position
    ball->x += ball->dirX;
    ball->y += ball->dirY;

    // Check for collisions with walls
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->dirX *= -1; // Reverse horizontal direction
    }
    if (ball->y <= 0) {
        ball->dirY *= -1; // Reverse vertical direction
    }

    // Check for vertical paddle collision
    if (check_collision(ball, paddle, bricks)) {
        ball->dirY *= -1; // Reverse vertical direction
        (*score) += 10;   // Increment score
    }

    // Check for brick collision
    if (ball->y < HEIGHT && ball->y > 0) {
        if (bricks[ball->y][ball->x] == 1) {
            bricks[ball->y][ball->x] = 0; // Destroy brick
            ball->dirY *= -1; // Reverse vertical direction
            (*score) += 5;    // Increment score
        }
    }
}

int check_collision(Ball* ball, Paddle paddle, int bricks[HEIGHT][WIDTH]) {
    // Check if the ball hits the paddle
    if (ball->y == paddle.y && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        return 1; // Collision detected
    }
    return 0; // No collision
}

void update_bricks(int bricks[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i < HEIGHT / 2) {
                bricks[i][j] = 1; // Fill top half with bricks
            } else {
                bricks[i][j] = 0; // Empty bottom half
            }
        }
    }
}

int game_over(int bricks[HEIGHT][WIDTH]) {
    // Check if there are any bricks left
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bricks[i][j] == 1) {
                return 0; // Game is not over
            }
        }
    }
    return 1; // Game is over
}