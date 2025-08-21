//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: cheerful
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SIZE 1
#define WIN_WIDTH 40
#define WIN_HEIGHT 20

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init_game(WINDOW *win);
void draw_border(WINDOW *win);
void draw_paddle(WINDOW *win, Paddle paddle);
void draw_ball(WINDOW *win, Ball ball);
void move_ball(Ball *ball, Paddle player1, Paddle player2);
void update_ai(Paddle *ai, Ball ball);
int check_collision(Ball ball, Paddle paddle);

int main() {
    initscr(); // Start curses mode
    noecho(); // Don't echo pressed keys
    cbreak(); // Disable line buffering
    curs_set(0); // Hide cursor
    srand(time(NULL)); // Seed random number generator

    WINDOW *win = newwin(WIN_HEIGHT, WIN_WIDTH, 1, 1); // Create a window
    keypad(win, TRUE); // Enable arrow keys
    nodelay(win, TRUE); // Non-blocking input

    Paddle player1 = {1, (WIN_HEIGHT - PADDLE_HEIGHT) / 2};
    Paddle ai = {WIN_WIDTH - 2, (WIN_HEIGHT - PADDLE_HEIGHT) / 2};
    Ball ball = {WIN_WIDTH / 2, WIN_HEIGHT / 2};

    int ball_dir_x = 1, ball_dir_y = 1; // Direction of the ball
    int ch;

    init_game(win);

    while (1) {
        ch = wgetch(win); // Get user input

        if (ch == 'q') break; // Quit if 'q' is pressed

        // Control player paddle
        if (ch == KEY_UP && player1.y > 0) player1.y--;
        if (ch == KEY_DOWN && player1.y < WIN_HEIGHT - PADDLE_HEIGHT) player1.y++;

        // Update AI player position
        update_ai(&ai, ball);
        
        // Move ball
        move_ball(&ball, player1, ai);
        
        // Redraw elements
        draw_border(win);
        draw_paddle(win, player1);
        draw_paddle(win, ai);
        draw_ball(win, ball);
        wrefresh(win); // Refresh the window

        usleep(100000); // Slight delay for smoother gameplay
    }

    endwin(); // End curses mode
    return 0;
}

void init_game(WINDOW *win) {
    box(win, 0, 0);
    mvwprintw(win, 0, 1, " Pong Game! Press 'q' to Exit ");
    wrefresh(win);
}

void draw_border(WINDOW *win) {
    box(win, 0, 0);
}

void draw_paddle(WINDOW *win, Paddle paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvwprintw(win, paddle.y + i, paddle.x, "|");
    }
}

void draw_ball(WINDOW *win, Ball ball) {
    mvwprintw(win, ball.y, ball.x, "o");
}

void move_ball(Ball *ball, Paddle player1, Paddle player2) {
    ball->x += 1; // Move right
    ball->y += 1; // Move down

    // Bounce off top and bottom walls
    if (ball->y <= 0 || ball->y >= WIN_HEIGHT - BALL_SIZE) {
        ball->y = ball->y <= 0 ? 1 : WIN_HEIGHT - 2; // Reset position
    }

    // Check collision with paddles
    if (check_collision(*ball, player1) || check_collision(*ball, player2)) {
        ball->x = ball->x <= player1.x + 1 ? player1.x + 1 : player2.x - 1; // Bounce
    }

    // Reset ball if out of bounds
    if (ball->x < 0 || ball->x >= WIN_WIDTH) {
        ball->x = WIN_WIDTH / 2;
        ball->y = WIN_HEIGHT / 2;
    }
}

void update_ai(Paddle *ai, Ball ball) {
    if (ball.y > ai->y + PADDLE_HEIGHT) { // Move down
        if (ai->y < WIN_HEIGHT - PADDLE_HEIGHT) ai->y++;
    } else if (ball.y < ai->y) { // Move up
        if (ai->y > 0) ai->y--;
    }
}

int check_collision(Ball ball, Paddle paddle) {
    return ball.x == paddle.x && ball.y >= paddle.y && ball.y < paddle.y + PADDLE_HEIGHT;
}