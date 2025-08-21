//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: grateful
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PLAYER_PADDLE '|'
#define AI_PADDLE '|'

typedef struct {
    int x, y;
    int dy;
} Ball;

typedef struct {
    int y;
} Paddle;

void initialize();
void clear_screen();
void draw_border();
void draw_ball(Ball ball);
void draw_paddle(Paddle paddle, int x);
void update_ball(Ball* ball, Paddle player_paddle, Paddle ai_paddle);
void move_ai_paddle(Paddle* ai_paddle, Ball ball);
int check_collision(Ball ball, Paddle player_paddle, Paddle ai_paddle);

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1};
    Paddle player_paddle = {HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai_paddle = {HEIGHT / 2 - PADDLE_HEIGHT / 2};

    int player_score = 0, ai_score = 0;

    initialize();

    while (1) {
        clear_screen();
        draw_border();
        draw_ball(ball);
        draw_paddle(player_paddle, 1);
        draw_paddle(ai_paddle, WIDTH - 2);
        mvprintw(0, WIDTH / 2 - 5, "Player: %d  AI: %d", player_score, ai_score);

        int ch = getch();
        switch (ch) {
            case 'w':
                if (player_paddle.y > 1)
                    player_paddle.y--;
                break;
            case 's':
                if (player_paddle.y < HEIGHT - PADDLE_HEIGHT)
                    player_paddle.y++;
                break;
            case 'q':
                goto end; // Exit the game
        }

        move_ai_paddle(&ai_paddle, ball);
        update_ball(&ball, player_paddle, ai_paddle);

        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            if (ball.x <= 0) ai_score++;
            if (ball.x >= WIDTH - 1) player_score++;
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2;
            ball.dy = 1;
        }

        refresh();
        napms(100); // Frame rate control
    }

end:
    endwin(); // End ncurses window
    return 0;
}

void initialize() {
    initscr(); // Start curses mode
    noecho(); // Don't echo pressed keys
    cbreak(); // React to keys immediately
    keypad(stdscr, TRUE); // Enable arrow keys
    curs_set(0); // Hide cursor
}

void clear_screen() {
    clear();
}

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        mvprintw(0, i, "-");
        mvprintw(HEIGHT - 1, i, "-");
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i, 0, "|");
        mvprintw(i, WIDTH - 1, "|");
    }
}

void draw_ball(Ball ball) {
    mvprintw(ball.y, ball.x, "%c", BALL_SYMBOL);
}

void draw_paddle(Paddle paddle, int x) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle.y + i, x, "%c", (x == 1 ? PLAYER_PADDLE : AI_PADDLE));
    }
}

void update_ball(Ball* ball, Paddle player_paddle, Paddle ai_paddle) {
    ball->x += 1;
    ball->y += ball->dy;

    // Bounce on top and bottom walls
    if (ball->y <= 1 || ball->y >= HEIGHT - 2) {
        ball->dy *= -1;
    }
}

void move_ai_paddle(Paddle* ai_paddle, Ball ball) {
    if (ball.y < ai_paddle->y + PADDLE_HEIGHT / 2) {
        if (ai_paddle->y > 1) ai_paddle->y--;
    } else if (ball.y > ai_paddle->y + PADDLE_HEIGHT / 2) {
        if (ai_paddle->y < HEIGHT - PADDLE_HEIGHT) ai_paddle->y++;
    }
}

int check_collision(Ball ball, Paddle player_paddle, Paddle ai_paddle) {
    // Check for player paddle collision
    if (ball.x <= 2 && ball.y >= player_paddle.y && ball.y < player_paddle.y + PADDLE_HEIGHT) {
        return 1;
    }
    // Check for AI paddle collision
    if (ball.x >= WIDTH - 3 && ball.y >= ai_paddle.y && ball.y < ai_paddle.y + PADDLE_HEIGHT) {
        return 1;
    }
    return 0;
}