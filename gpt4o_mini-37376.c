//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: intelligent
#include <ncurses.h>
#include <unistd.h>

#define PADDLE_WIDTH 1
#define PADDLE_HEIGHT 4
#define BALL 'O'
#define PADDLE '|'
#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;  // Ball's position
    int vel_x, vel_y;  // Ball's velocity
} Ball;

typedef struct {
    int y;  // Paddle's position
} Paddle;

void draw_paddle(int x, int y) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(y + i, x, PADDLE);
    }
}

void draw_ball(Ball *ball) {
    mvaddch(ball->y, ball->x, BALL);
}

void clear_ball(Ball *ball) {
    mvaddch(ball->y, ball->x, ' ');
}

void update_ball(Ball *ball) {
    ball->x += ball->vel_x;
    ball->y += ball->vel_y;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->vel_y *= -1;  // Bounce off top and bottom
    }
}

void ai_move(Paddle *ai, Ball *ball) {
    if (ai->y + PADDLE_HEIGHT / 2 < ball->y) {
        ai->y++;
    } else if (ai->y + PADDLE_HEIGHT / 2 > ball->y) {
        ai->y--;
    }

    // Keep AI paddle within the screen
    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - PADDLE_HEIGHT) ai->y = HEIGHT - PADDLE_HEIGHT;
}

int main() {
    initscr();               // Start curses mode
    noecho();                // Don't echo pressed keys
    cbreak();               // Disable line buffering
    curs_set(FALSE);        // Hide the cursor

    // Initial ball settings
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    // Player paddle
    Paddle player = {HEIGHT / 2 - PADDLE_HEIGHT / 2};
    // AI paddle
    Paddle ai = {HEIGHT / 2 - PADDLE_HEIGHT / 2};

    while (1) {
        // Input handling
        int ch = getch();
        if (ch == 'q') break;  // Quit if 'q' is pressed
        if (ch == KEY_UP && player.y > 0) player.y--;
        if (ch == KEY_DOWN && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;

        // Clear the screen
        clear();

        // Draw paddles and ball
        draw_paddle(0, player.y);  // Player paddle on left
        draw_paddle(WIDTH - PADDLE_WIDTH, ai.y);  // AI paddle on right
        draw_ball(&ball);

        // Update ball position
        update_ball(&ball);

        // Ball collision with paddles
        if (ball.x == 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ball.vel_x *= -1;  // Bounce back if hitting player paddle
        } else if (ball.x == WIDTH - 2 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ball.vel_x *= -1;  // Bounce back if hitting AI paddle
        } else if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            ball.x = WIDTH / 2; // Reset ball position
            ball.y = HEIGHT / 2; // Reset ball position
            ball.vel_x = 1; // Reset ball velocity
        }

        // AI paddle movement
        ai_move(&ai, &ball);

        // Refresh the screen
        refresh();
        usleep(80000); // Control the speed of the game
    }

    endwin();  // End ncurses mode
    return 0;
}