//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: artistic
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 2

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize_game(Ball *ball, Paddle *paddle);
void draw_border();
void draw_ball(Ball ball);
void draw_paddle(Paddle paddle);
void draw_bricks(int brick_map[HEIGHT][WIDTH]);
void update_ball(Ball *ball, Paddle paddle, int brick_map[HEIGHT][WIDTH], int *score);
void check_collision(Ball *ball, Paddle paddle);
void check_brick_collision(Ball *ball, int brick_map[HEIGHT][WIDTH]);

int main() {
    Ball ball;
    Paddle paddle;
    int brick_map[HEIGHT][WIDTH] = {0};
    int score = 0;

    initscr();              // Start curses mode
    noecho();               // Disable echoing of input
    cbreak();               // Disable line buffering
    keypad(stdscr, TRUE);   // Enable special keys capture
    curs_set(FALSE);        // Hide the cursor
    srand(time(0));

    initialize_game(&ball, &paddle);

    // Create bricks
    for (int i = 0; i < HEIGHT / BRICK_HEIGHT; i++) {
        for (int j = 0; j < WIDTH / BRICK_WIDTH; j++) {
            brick_map[i][j] = 1; // Create bricks
        }
    }

    while (1) {
        clear();               // Clear the screen
        draw_border();         // Draw border
        draw_ball(ball);       // Draw ball
        draw_paddle(paddle);   // Draw paddle
        draw_bricks(brick_map); // Draw bricks

        // Display score
        mvprintw(0, WIDTH + 2, "Score: %d", score);
        refresh();

        // Move paddle based on input
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 1) {
            paddle.x--;
        } else if (ch == KEY_RIGHT && paddle.x < WIDTH - 5) {
            paddle.x++;
        }

        // Update ball position
        update_ball(&ball, paddle, brick_map, &score);
        usleep(50000); // Better control over the game speed
    }

    endwin(); // End curses mode
    return 0;
}

void initialize_game(Ball *ball, Paddle *paddle) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    paddle->x = WIDTH / 2 - 2;
    paddle->y = HEIGHT - 1;
}

void draw_border() {
    for (int i = 0; i < WIDTH + 2; i++) {
        mvaddch(0, i, '#'); // Top border
        mvaddch(HEIGHT + 1, i, '#'); // Bottom border
    }
    for (int i = 1; i < HEIGHT + 1; i++) {
        mvaddch(i, 0, '#'); // Left border
        mvaddch(i, WIDTH + 1, '#'); // Right border
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, 'O'); // Draw ball
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < 5; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    } // Draw paddle
}

void draw_bricks(int brick_map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT / BRICK_HEIGHT; i++) {
        for (int j = 0; j < WIDTH / BRICK_WIDTH; j++) {
            if (brick_map[i][j] == 1) {
                for (int k = 0; k < BRICK_HEIGHT; k++) {
                    for (int l = 0; l < BRICK_WIDTH; l++) {
                        mvaddch(i * BRICK_HEIGHT + k + 1, j * BRICK_WIDTH + l + 1, '#');
                    }
                }
            }
        }
    }
}

void update_ball(Ball *ball, Paddle paddle, int brick_map[HEIGHT][WIDTH], int *score) {
    ball->y++;
    
    check_collision(ball, paddle);
    check_brick_collision(ball, brick_map);
}

void check_collision(Ball *ball, Paddle paddle) {
    if (ball->y == paddle.y && ball->x >= paddle.x && ball->x <= paddle.x + 4) {
        ball->y--; // Reflect ball
    } else if (ball->y >= HEIGHT) {
        ball->y = HEIGHT / 2; // Reset ball
        ball->x = WIDTH / 2; // Reset ball
    }
}

void check_brick_collision(Ball *ball, int brick_map[HEIGHT][WIDTH]) {
    int brick_x = ball->x / BRICK_WIDTH;
    int brick_y = (ball->y - 1) / BRICK_HEIGHT;
    
    if (brick_map[brick_y][brick_x] == 1) {
        ball->y--; // Reflect ball
        brick_map[brick_y][brick_x] = 0; // Remove brick
    }
}