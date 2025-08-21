//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_WIDTH 1
#define PADDLE_HEIGHT 4

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y; // position of the paddle
} Paddle;

void draw_Ball(Ball *ball) {
    mvprintw(ball->y, ball->x, "O");
}

void draw_Paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle->y + i, paddle->x, "|");
    }
}

void move_Ball(Ball *ball, int *ball_dx, int *ball_dy, Paddle *opponent) {
    ball->x += *ball_dx;
    ball->y += *ball_dy;

    // Ball collision with top and bottom
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        *ball_dy = -(*ball_dy);
        ball->y += *ball_dy; // Move back to stay in bounds
    }

    // Ball collision with paddles
    if (ball->x <= 1 || (ball->x >= opponent->x && ball->y >= opponent->y && ball->y < opponent->y + PADDLE_HEIGHT)) {
        *ball_dx = -(*ball_dx); // Reverse ball direction
    }

    // Ball out of bounds
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2; // Reset the ball's position
    }
}

void move_Opponent(Paddle *opponent, Ball *ball) {
    if (ball->y < opponent->y) {
        opponent->y -= 1; // Move up
    } else if (ball->y > opponent->y + PADDLE_HEIGHT - 1) {
        opponent->y += 1; // Move down
    }
    
    // Keep the opponent's paddle within bounds
    if (opponent->y < 0) opponent->y = 0;
    if (opponent->y > HEIGHT - PADDLE_HEIGHT) opponent->y = HEIGHT - PADDLE_HEIGHT;
}

int main() {
    // Initialize ncurses
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(FALSE);
    
    // Initialize game elements
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {0, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle opponent = {WIDTH - 1, HEIGHT / 2 - PADDLE_HEIGHT / 2};

    int ball_dx = 1, ball_dy = 1;
    int ch;

    while (1) {
        clear();

        // Draw paddles and ball
        draw_Ball(&ball);
        draw_Paddle(&player);
        draw_Paddle(&opponent);
        
        // Handle user input
        ch = getch();
        if (ch == 'q') break; // Quit the game
        if (ch == KEY_UP && player.y > 0) player.y -= 1;
        if (ch == KEY_DOWN && player.y < HEIGHT - PADDLE_HEIGHT) player.y += 1;

        // Move the ball and opponent
        move_Ball(&ball, &ball_dx, &ball_dy, &opponent);
        move_Opponent(&opponent, &ball);

        refresh();
        usleep(100000); // Control game speed
    }

    // Close ncurses
    endwin();
    return 0;
}