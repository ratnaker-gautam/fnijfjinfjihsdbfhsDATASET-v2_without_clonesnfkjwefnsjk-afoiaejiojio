//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: interoperable
#include <ncurses.h>
#include <unistd.h>  // for usleep
#include <stdlib.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, vx, vy;
} Ball;

void initialize();
void draw(Paddle player, Paddle ai, Ball ball);
void update(Paddle *player, Paddle *ai, Ball *ball);
void move_ball(Ball *ball, Paddle ai, Paddle player);
void ai_move(Paddle *ai, Ball ball);
int collision(Paddle paddle, Ball ball);
void cleanup();

int main() {
    Paddle player = {1, HEIGHT / 2 - 1};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - 1};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    initialize();

    while (1) {
        draw(player, ai, ball);
        update(&player, &ai, &ball);
        usleep(100000); // Control the game speed
    }

    cleanup();
    return 0;
}

void initialize() {
    initscr();            // Start curses mode
    noecho();             // Don't echo input
    cbreak();             // Disable line buffering
    curs_set(0);          // Hide the cursor
    timeout(0);           // Non-blocking input
    keypad(stdscr, TRUE); // Enable arrow keys
    refresh();
}

void draw(Paddle player, Paddle ai, Ball ball) {
    clear();
    mvprintw(player.y, player.x, "||");
    mvprintw(ai.y, ai.x, "||");
    mvprintw(ball.y, ball.x, "O");
    refresh();
}

void update(Paddle *player, Paddle *ai, Ball *ball) {
    int ch = getch();
    if (ch == KEY_UP && player->y > 0) {
        player->y--;
    }
    if (ch == KEY_DOWN && player->y < HEIGHT - 2) {
        player->y++;
    }
    move_ball(ball, *ai, *player);
    ai_move(ai, *ball);
}

void move_ball(Ball *ball, Paddle ai, Paddle player) {
    ball->x += ball->vx;
    ball->y += ball->vy;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->vy *= -1; // Bounce off top and bottom
    }

    if (collision(player, *ball) || collision(ai, *ball)) {
        ball->vx *= -1; // Bounce off paddles
    }

    if (ball->x <= 0 || ball->x >= WIDTH) {
        // Reset ball if it goes out of bounds (not part of the main game loop)
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->vx = ball->vx < 0 ? 1 : -1; // Change direction randomly
        ball->vy = (rand() % 2) == 0 ? 1 : -1; // Random vertical direction
    }
}

void ai_move(Paddle *ai, Ball ball) {
    if (ball.y < ai->y && ai->y > 0) {
        ai->y--; // Move AI paddle up
    } else if (ball.y > ai->y + 1 && ai->y < HEIGHT - 2) {
        ai->y++; // Move AI paddle down
    }
}

int collision(Paddle paddle, Ball ball) {
    return (ball.x == paddle.x && ball.y >= paddle.y && ball.y <= paddle.y + 1);
}

void cleanup() {
    endwin(); // End curses mode
}