//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define NUM_BRICKS 24
#define BRICK_WIDTH 3
#define BRICK_HEIGHT 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int bricks[NUM_BRICKS][2]; // brick x, y positions
    int brick_count;
} BrickLayout;

Ball ball;
int paddle_x;
int score;
BrickLayout layout;

void init_game() {
    initscr(); // initialize ncurses
    noecho();    // do not echo pressed keys
    curs_set(FALSE); // hide the cursor
    keypad(stdscr, TRUE); // enable arrow keys
    timeout(100); // refresh every 100 ms

    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;
    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;
    score = 0;

    // Initialize bricks
    layout.brick_count = 0;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 3; ++j) {
            layout.bricks[layout.brick_count][0] = i * (BRICK_WIDTH + 1);
            layout.bricks[layout.brick_count][1] = j;
            layout.brick_count++;
        }
    }
}

void draw_ball() {
    mvprintw(ball.y, ball.x, "O");
}

void draw_paddle() {
    mvprintw(HEIGHT - 1, paddle_x, "-------");
}

void draw_bricks() {
    for (int i = 0; i < layout.brick_count; ++i) {
        mvprintw(layout.bricks[i][1], layout.bricks[i][0], "###");
    }
}

void update_ball() {
    ball.y--;
    if (ball.y < 0) {
        ball.y = HEIGHT - 1; // Reset ball if it hits the top
    }

    // Check for collision with paddle
    if (ball.y == HEIGHT - 1 && ball.x >= paddle_x && ball.x < paddle_x + PADDLE_WIDTH) {
        ball.y -= 1; // Bounce the ball
        score++;
    }

    // Check for collision with bricks
    for (int i = 0; i < layout.brick_count; ++i) {
        if (ball.y == layout.bricks[i][1] && ball.x >= layout.bricks[i][0] && ball.x < layout.bricks[i][0] + BRICK_WIDTH) {
            ball.y -= 1; // Remove brick
            layout.bricks[i][1] = HEIGHT; // Move brick out of screen
            score++;
        }
    }
}

void game_over() {
    endwin();
    printf("Game Over! Your score: %d\n", score);
    exit(0);
}

int main() {
    init_game();
    
    while (1) {
        clear();
        draw_ball();
        draw_paddle();
        draw_bricks();
        mvprintw(HEIGHT + 1, 0, "Score: %d", score);
        refresh();

        int ch = getch();
        switch (ch) {
            case KEY_LEFT:
                if (paddle_x > 0) paddle_x--;
                break;
            case KEY_RIGHT:
                if (paddle_x < WIDTH - PADDLE_WIDTH) paddle_x++;
                break;
            case 'q':
                game_over();
                break;
        }

        update_ball();
        usleep(100000); // Sleep for a short period to control the speed
    }

    endwin();
    return 0;
}