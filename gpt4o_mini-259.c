//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define AI_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y; // X position is fixed; Y position is variable
} Paddle;

// Function declarations
void init();
void end();
void draw_border();
void draw_ball(Ball *ball);
void draw_paddle(Paddle *paddle);
void move_ball(Ball *ball, Paddle *player_paddle, Paddle *ai_paddle);
void ai_move(Paddle *ai_paddle, Ball *ball);

int main() {
    // Initialize ncurses
    init();

    // Create game entities
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player_paddle = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai_paddle = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};

    char input;
    int game_running = 1;

    while (game_running) {
        clear();
        draw_border();
        draw_ball(&ball);
        draw_paddle(&player_paddle);
        draw_paddle(&ai_paddle);

        // Check for user input
        if (getch() != ERR) {
            input = getch();
            if (input == 'q') game_running = 0; // Quit game
            if (input == 'w' && player_paddle.y > 1) player_paddle.y--; // Move up
            if (input == 's' && player_paddle.y < HEIGHT - PADDLE_HEIGHT - 1) player_paddle.y++; // Move down
        }

        // Move ball and AI
        move_ball(&ball, &player_paddle, &ai_paddle);
        ai_move(&ai_paddle, &ball);

        refresh();
        usleep(100000);
    }

    end();
    return 0;
}

void init() {
    initscr();          // Start ncurses mode
    noecho();           // Don't echo input characters
    cbreak();           // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys
    curs_set(0);        // Hide the cursor
    timeout(0);         // Non-blocking getch
}

void end() {
    endwin();          // End ncurses mode
}

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '#');
        mvaddch(HEIGHT, i, '#');
    }
    for (int i = 0; i <= HEIGHT; i++) {
        mvaddch(i, 0, '#');
        mvaddch(i, WIDTH - 1, '#');
    }
}

void draw_ball(Ball *ball) {
    mvaddch(ball->y, ball->x, BALL_SYMBOL);
}

void draw_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle->y + i, paddle->x, PADDLE_SYMBOL);
    }
}

void move_ball(Ball *ball, Paddle *player_paddle, Paddle *ai_paddle) {
    static int dir_x = 1;
    static int dir_y = 1;

    // Move ball
    ball->x += dir_x;
    ball->y += dir_y;

    // Ball collision with top and bottom
    if (ball->y <= 1 || ball->y >= HEIGHT - 1) {
        dir_y = -dir_y;
    }

    // Ball collision with paddles
    if (ball->x <= player_paddle->x + 1 && ball->y >= player_paddle->y && ball->y < player_paddle->y + PADDLE_HEIGHT) {
        dir_x = -dir_x; // Reflect ball
    } else if (ball->x >= ai_paddle->x - 1 && ball->y >= ai_paddle->y && ball->y < ai_paddle->y + PADDLE_HEIGHT) {
        dir_x = -dir_x; // Reflect ball
    }

    // Reset ball if it goes out of bounds
    if (ball->x <= 0 || ball->x >= WIDTH) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void ai_move(Paddle *ai_paddle, Ball *ball) {
    // Simple AI: move towards the ball
    if (ball->y < ai_paddle->y && ai_paddle->y > 1) {
        ai_paddle->y -= AI_SPEED;
    } else if (ball->y >= ai_paddle->y + PADDLE_HEIGHT && ai_paddle->y < HEIGHT - PADDLE_HEIGHT - 1) {
        ai_paddle->y += AI_SPEED;
    }
}