//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 8
#define MAX_BRICKS 50

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int exists;
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[MAX_BRICKS];
int brick_count = 0;
int score = 0;
int direction_x = 1, direction_y = -1; // Ball movement direction

void setup() {
    initscr();              // Start curses mode
    curs_set(0);           // Hide the cursor
    noecho();              // Don't echo pressed keys
    cbreak();              // Capture all input events
    keypad(stdscr, TRUE);  // Enable special keys
    srand(time(NULL));     // Seed random number generator
    
    // Initialize paddle
    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = HEIGHT - 1;

    // Initialize ball
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;

    // Initialize bricks
    for (int i = 0; i < MAX_BRICKS; i++) {
        bricks[i].exists = 0; // start with all bricks as non-existent
    }

    // Create some bricks
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10 && brick_count < MAX_BRICKS; j++) {
            bricks[brick_count].x = j * 4;
            bricks[brick_count].y = i;
            bricks[brick_count].exists = 1; // Brick exists
            brick_count++;
        }
    }
}

void draw() {
    clear();
    for (int i = 0; i < brick_count; i++) {
        if (bricks[i].exists) {
            mvprintw(bricks[i].y, bricks[i].x, "###");
        }
    }
    mvprintw(ball.y, ball.x, "O"); // Draw ball
    mvprintw(paddle.y, paddle.x, "########"); // Draw paddle
    mvprintw(HEIGHT + 1, 0, "Score: %d", score); // Draw score
    refresh();
}

void update() {
    // Update ball position
    ball.x += direction_x;
    ball.y += direction_y;

    // Check for collision with walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        direction_x *= -1; // Reverse direction
    }
    if (ball.y <= 0) {
        direction_y *= -1; // Reverse direction
    }
    if (ball.y >= HEIGHT) {
        ball.x = WIDTH / 2; // Reset ball
        ball.y = HEIGHT / 2;
        direction_y = -1;
        score = 0; // Reset score
    }

    // Check for collision with paddle
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH) {
        direction_y *= -1; // Reverse direction
    }

    // Check for collision with bricks
    for (int i = 0; i < brick_count; i++) {
        if (bricks[i].exists && ball.y == bricks[i].y && ball.x >= bricks[i].x && ball.x < bricks[i].x + 3) {
            bricks[i].exists = 0; // Remove brick
            direction_y *= -1; // Reverse direction
            score += 10; // Increase score
        }
    }
}

void cleanup() {
    endwin(); // End curses mode
}

int main() {
    setup();
    
    int ch;
    while (1) {
        draw();
        
        // Input handling
        timeout(100); // Wait for input for 100 ms
        ch = getch();
        
        if (ch == 'q') break; // Quit on 'q'
        if (ch == KEY_LEFT && paddle.x > 0) paddle.x--;
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;

        update(); // Update game state
        usleep(50000); // Delay for smooth movement
    }

    cleanup();
    return 0;
}