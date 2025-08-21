//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define SCREEN_WIDTH 40
#define SCREEN_HEIGHT 20

typedef struct {
    int x, y;
    int dy; // delta y
} Paddle;

typedef struct {
    int x, y;
    int dx, dy; // delta x and delta y
} Ball;

void draw_paddle(Paddle *paddle);
void draw_ball(Ball *ball);
void update_ball(Ball *ball, Paddle *paddle1, Paddle *paddle2);
void move_paddle(Paddle *paddle, int input);
void ai_move(Paddle *ai_paddle, Ball *ball);
void initialize_game(Paddle *paddle1, Paddle *paddle2, Ball *ball);
void clear_screen();

int main() {
    Paddle player_paddle, ai_paddle;
    Ball ball;

    initscr(); // Start ncurses mode
    cbreak(); // Disable line buffering
    noecho(); // Don't show input
    curs_set(FALSE); // Hide cursor

    initialize_game(&player_paddle, &ai_paddle, &ball);

    while (1) {
        clear_screen();
        mvprintw(0, 0, "Use W/S to move up/down. Q to exit.");
        mvprintw(1, 0, "Player's Paddle Position: %d", player_paddle.y);
        mvprintw(2, 0, "AI's Paddle Position: %d", ai_paddle.y);
        
        draw_paddle(&player_paddle);
        draw_paddle(&ai_paddle);
        draw_ball(&ball);
        refresh();

        int input = getch();
        if (input == 'q') break; // Exit if 'q' is pressed

        move_paddle(&player_paddle, input);
        ai_move(&ai_paddle, &ball);

        update_ball(&ball, &player_paddle, &ai_paddle);
        usleep(100000); // Sleep for 100ms
    }

    endwin(); // End ncurses mode
    return 0;
}

void initialize_game(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1;
    player->y = SCREEN_HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai->x = SCREEN_WIDTH - 2;
    ai->y = SCREEN_HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ball->x = SCREEN_WIDTH / 2;
    ball->y = SCREEN_HEIGHT / 2;
    ball->dx = 1; // Move right initially
    ball->dy = 1; // Move down initially
}

void draw_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle->y + i, paddle->x, PADDLE_SYMBOL);
    }
}

void draw_ball(Ball *ball) {
    mvaddch(ball->y, ball->x, BALL_SYMBOL);
}

void update_ball(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Collision with top and bottom walls
    if (ball->y <= 0 || ball->y >= SCREEN_HEIGHT - 1) {
        ball->dy = -ball->dy; // Reverse the y direction
    }

    // Collision with paddles
    if ((ball->x == paddle1->x && ball->y >= paddle1->y && ball->y < paddle1->y + PADDLE_HEIGHT) ||
        (ball->x == paddle2->x && ball->y >= paddle2->y && ball->y < paddle2->y + PADDLE_HEIGHT)) {
        ball->dx = -ball->dx; // Reverse the x direction
    }

    // Reset if ball goes out of bounds
    if (ball->x <= 0 || ball->x >= SCREEN_WIDTH) {
        ball->x = SCREEN_WIDTH / 2;
        ball->y = SCREEN_HEIGHT / 2;
        ball->dx = 1;
        ball->dy = 1;
    }
}

void move_paddle(Paddle *paddle, int input) {
    if (input == 'w' && paddle->y > 0) {
        paddle->y--;
    }
    else if (input == 's' && paddle->y < SCREEN_HEIGHT - PADDLE_HEIGHT) {
        paddle->y++;
    }
}

void ai_move(Paddle *ai_paddle, Ball *ball) {
    if (ai_paddle->y + PADDLE_HEIGHT / 2 < ball->y && ai_paddle->y < SCREEN_HEIGHT - PADDLE_HEIGHT) {
        ai_paddle->y++;
    }
    else if (ai_paddle->y + PADDLE_HEIGHT / 2 > ball->y && ai_paddle->y > 0) {
        ai_paddle->y--;
    }
}

void clear_screen() {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            mvaddch(y, x, ' ');
        }
    }
}