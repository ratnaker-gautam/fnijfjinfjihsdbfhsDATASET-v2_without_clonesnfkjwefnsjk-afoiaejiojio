//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: configurable
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 1
#define PADDLE_HEIGHT 5
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'

typedef struct {
    int x, y;
    int dy; // Ball direction (1 or -1 for vertical movement)
} Ball;

typedef struct {
    int x, y; // Position of the paddle
} Paddle;

void initialize();
void draw(Ball ball, Paddle player, Paddle ai);
void update_ball(Ball *ball, Paddle player, Paddle ai);
void update_ai(Paddle *ai, Ball ball);
void handle_input(Paddle *player);
void game_loop();

int main() {
    initialize();
    game_loop();
    endwin();
    return 0;
}

void initialize() {
    initscr(); // Start curses mode
    cbreak(); // Disable line buffering
    noecho(); // Don't echo input
    keypad(stdscr, TRUE); // Enable special keys
    curs_set(0); // Hide cursor
    nodelay(stdscr, TRUE); // Make getch() non-blocking
    srand(time(NULL));
}

void draw(Ball ball, Paddle player, Paddle ai) {
    clear();
    
    mvaddch(ball.y, ball.x, BALL_CHAR);
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player.y + i, player.x, PADDLE_CHAR);
        mvaddch(ai.y + i, ai.x, PADDLE_CHAR);
    }
    
    refresh();
}

void update_ball(Ball *ball, Paddle player, Paddle ai) {
    ball->y += ball->dy;
    
    // Ball hits top or bottom
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dy *= -1;
    }
    
    // Ball hits player paddle
    if (ball->x == player.x + PADDLE_WIDTH && ball->y >= player.y && ball->y < player.y + PADDLE_HEIGHT) {
        ball->x++; // Move ball away after collision
    }
    
    // Ball hits AI paddle
    if (ball->x == ai.x && ball->y >= ai.y && ball->y < ai.y + PADDLE_HEIGHT) {
        ball->x--; // Move ball away after collision
    }
    
    // Move ball outside the paddles
    if (ball->x <= 0 || ball->x >= WIDTH) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dy = (rand() % 2 == 0) ? 1 : -1; // randomize direction
    }
}

void update_ai(Paddle *ai, Ball ball) {
    if (ball.y < ai->y && ai->y > 0) {
        ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1 && ai->y < HEIGHT - PADDLE_HEIGHT) {
        ai->y++;
    }
}

void handle_input(Paddle *player) {
    int ch = getch();
    switch(ch) {
        case KEY_UP:
            if (player->y > 0) player->y--;
            break;
        case KEY_DOWN:
            if (player->y < HEIGHT - PADDLE_HEIGHT) player->y++;
            break;
    }
}

void game_loop() {
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1};
    Paddle player = {WIDTH - 1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {0, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    
    while (1) {
        handle_input(&player);
        update_ai(&ai, ball);
        update_ball(&ball, player, ai);
        draw(ball, player, ai);
        usleep(10000); // Delay to control game speed
    }
}