//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

// Game constants
#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 8
#define BRICK_ROWS 3
#define BRICK_COLUMNS 10

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

char bricks[BRICK_ROWS][BRICK_COLUMNS];
Ball ball;
Paddle paddle;
int running = 1;

void initialize_game() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            bricks[i][j] = '#'; // Initialize bricks
        }
    }
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 3;
    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
}

void draw() {
    clear();
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            if (bricks[i][j]) {
                mvaddch(i + 1, j + 1, bricks[i][j]);
            }
        }
    }
    mvaddch(ball.y, ball.x, 'O'); // Draw the ball
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(HEIGHT - 1, paddle.x + i, '=');
    }
    refresh();
}

void* update_ball_position(void* arg) {
    int dx = 1;  // Ball movement in x direction
    int dy = -1; // Ball movement in y direction

    while (running) {
        ball.x += dx;
        ball.y += dy;

        // Check for wall collision
        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            dx *= -1; // Reverse direction
        }
        if (ball.y <= 0) {
            dy *= -1; // Reverse direction
        }

        // Check for paddle collision
        if (ball.y == HEIGHT - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
            dy *= -1; // Reverse direction
        }

        // Check for brick collision
        if (ball.y < BRICK_ROWS + 1 && ball.x >= 1 && ball.x <= BRICK_COLUMNS) {
            if (bricks[ball.y - 1][ball.x - 1] == '#') {
                bricks[ball.y - 1][ball.x - 1] = 0; // Break the brick
                dy *= -1; // Reverse direction
            }
        }

        // Check if ball is out of bounds
        if (ball.y >= HEIGHT) {
            running = 0; // Game over
        }

        usleep(50000); // Control frame rate
    }
    return NULL;
}

void* handle_input(void* arg) {
    int ch;
    while (running) {
        ch = getch(); // Get user input
        if (ch == 'q') {
            running = 0; // Quit the game
            break;
        }
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        }
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x++;
        }
    }
    return NULL;
}

int main() {
    initscr(); // Start ncurses
    noecho(); // Don't echo pressed keys
    cbreak(); // Disable line buffering
    curs_set(0); // Hide the cursor
    keypad(stdscr, TRUE); // Enable special keys
    timeout(0); // Non-blocking input

    initialize_game();

    pthread_t ball_thread, input_thread;
    pthread_create(&ball_thread, NULL, update_ball_position, NULL);
    pthread_create(&input_thread, NULL, handle_input, NULL);

    while (running) {
        draw();
    }

    pthread_join(ball_thread, NULL);
    pthread_join(input_thread, NULL);
    
    endwin(); // End ncurses mode
    printf("Game Over! Thanks for playing!\n");
    return 0;
}