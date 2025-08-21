//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 60
#define HEIGHT 20
#define PADDLE_HEIGHT 3

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y; // Position of the paddle
} Paddle;

Paddle player, ai;
Ball ball;
int ball_dx = 1, ball_dy = 1;

void setup() {
    player.x = 5;
    player.y = HEIGHT / 2;
    ai.x = WIDTH - 6;
    ai.y = HEIGHT / 2;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
}

void draw_borders() {
    for (int i = 0; i < WIDTH; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT-1, i, "#");
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH-1, "#");
    }
}

void draw_paddle(Paddle p) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(p.y + i, p.x, "|");
    }
}

void draw_ball() {
    mvprintw(ball.y, ball.x, "O");
}

void clear_ball() {
    mvprintw(ball.y, ball.x, " ");
}

void update_ball() {
    clear_ball();
    ball.x += ball_dx;
    ball.y += ball_dy;

    // Bounce off top and bottom walls
    if (ball.y <= 1 || ball.y >= HEIGHT - 2) {
        ball_dy = -ball_dy;
    }

    // Bounce off paddles
    if ((ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) || 
        (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT)) {
        ball_dx = -ball_dx;
    }

    // Reset if out of bounds
    if (ball.x < 1 || ball.x > WIDTH - 2) {
        setup(); // Reset game
    }
}

void ai_move() {
    if (ball.y < ai.y) {
        ai.y -= 1; // Move up
    } else if (ball.y >= ai.y + PADDLE_HEIGHT) {
        ai.y += 1; // Move down
    }

    // Keep AI paddle within the borders
    if (ai.y < 1) ai.y = 1;
    if (ai.y > HEIGHT - PADDLE_HEIGHT - 1) ai.y = HEIGHT - PADDLE_HEIGHT - 1;
}

void game_loop() {
    while (1) {
        clear();
        draw_borders();
        draw_paddle(player);
        draw_paddle(ai);
        draw_ball();
        refresh();

        int ch = getch();
        if (ch == 'q') break; // Quit game
        if (ch == 'w' && player.y > 1) player.y--; // Move up
        if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT - 1) player.y++; // Move down

        ai_move();
        update_ball();
        usleep(50000); // Control game speed
    }
}

int main() {
    srand(time(NULL));
    initscr();  // Start ncurses mode
    cbreak();   // Disable line buffering
    noecho();   // Don't echo pressed keys
    curs_set(0); // Hide the cursor
    setup();     // Initialize game variables
    game_loop(); // Start the game loop
    endwin();    // End ncurses mode
    return 0;
}