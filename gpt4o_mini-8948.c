//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: brave
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SIZE 1
#define HEIGHT 20
#define WIDTH 40

typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init_game();
void draw_elements(Paddle player, Paddle ai, Ball ball);
void update_ball(Ball *ball, Paddle player, Paddle ai);
void move_ai(Paddle *ai, Ball ball);
int check_collision(Ball ball, Paddle paddle);
void cleanup();

int main() {
    init_game();

    Paddle player = {1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    while (1) {
        int ch = getch();
        
        if (ch == 'w' && player.y > 0) player.y--;
        if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
        if (ch == 'q') break;  // quit game

        move_ai(&ai, ball);
        update_ball(&ball, player, ai);
        draw_elements(player, ai, ball);

        usleep(100000);  // Control game speed
    }

    cleanup();
    return 0;
}

void init_game() {
    initscr();            // Start curses mode
    cbreak();             // Line buffering disabled
    noecho();             // Don't echo pressed keys
    keypad(stdscr, TRUE); // Enable special keys
    nodelay(stdscr, TRUE); // Don't block on getch
}

void draw_elements(Paddle player, Paddle ai, Ball ball) {
    clear();
    
    // Draw player paddle
    for (int i = 0; i < PADDLE_HEIGHT; i++)
        mvaddch(player.y + i, player.x, '|');
    
    // Draw AI paddle
    for (int i = 0; i < PADDLE_HEIGHT; i++)
        mvaddch(ai.y + i, ai.x, '|');

    // Draw ball
    mvaddch(ball.y, ball.x, 'O');

    refresh(); // Render all changes
}

void update_ball(Ball *ball, Paddle player, Paddle ai) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y = -ball->dir_y;  // Bounce off top/bottom
    }

    if (check_collision(*ball, player) || check_collision(*ball, ai)) {
        ball->dir_x = -ball->dir_x;  // Bounce off paddles
    }

    if (ball->x < 0 || ball->x >= WIDTH) { // Reset when out of bounds
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dir_x = (rand() % 2) ? 1 : -1; // Randomize direction
        ball->dir_y = (rand() % 2) ? 1 : -1;
    }
}

void move_ai(Paddle *ai, Ball ball) {
    // Simple AI: Move towards the ball
    if (ball.y < ai->y && ai->y > 0) {
        ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1 && ai->y < HEIGHT - PADDLE_HEIGHT) {
        ai->y++;
    }
}

int check_collision(Ball ball, Paddle paddle) {
    return (ball.x == paddle.x && ball.y >= paddle.y && ball.y < paddle.y + PADDLE_HEIGHT);
}

void cleanup() {
    endwin(); // End curses mode
}