//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int score;
} Paddle;

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT - 1, i, "#");
    }
    for (int i = 1; i < HEIGHT - 1; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH - 1, "#");
    }
}

void draw_ball(Ball *ball) {
    mvprintw(ball->y, ball->x, "O");
}

void draw_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle->y + i, paddle->x, "|");
    }
}

void init_game(Ball *ball, Paddle *player, Paddle *ai) {
    player->x = 1;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    player->score = 0;

    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai->score = 0;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}

void update_ai(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y = ai->y > 1 ? ai->y - 1 : ai->y;
    }
    if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y = ai->y < HEIGHT - PADDLE_HEIGHT - 1 ? ai->y + 1 : ai->y;
    }
}

void move_ball(Ball *ball, int *vx, int *vy) {
    ball->x += *vx;
    ball->y += *vy;

    if (ball->y <= 1 || ball->y >= HEIGHT - 2) {
        *vy = -(*vy);
    }
}

int check_collision(Ball *ball, Paddle *paddle) {
    return (ball->x == paddle->x && ball->y >= paddle->y && ball->y < paddle->y + PADDLE_HEIGHT);
}

void reset_ball(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}

int main() {
    Ball ball;
    Paddle player, ai;
    int vx = BALL_SPEED, vy = 1;
    char input;

    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(100); // Wait for 100ms for user input

    init_game(&ball, &player, &ai);

    while (1) {
        clear();
        draw_border();
        draw_ball(&ball);
        draw_paddle(&player);
        draw_paddle(&ai);

        mvprintw(1, WIDTH / 2 - 5, "Player: %d  AI: %d", player.score, ai.score);
        refresh();

        // Input handling
        input = getch();
        if (input == 'q') {
            break; // Exit the game
        } else if (input == KEY_UP) {
            player.y = (player.y > 1) ? player.y - 1 : player.y;
        } else if (input == KEY_DOWN) {
            player.y = (player.y < HEIGHT - PADDLE_HEIGHT - 1) ? player.y + 1 : player.y;
        }

        // Update AI paddle position
        update_ai(&ball, &ai);
        
        // Move the ball
        move_ball(&ball, &vx, &vy);

        // Check for collisions with paddles
        if (check_collision(&ball, &player)) {
            vx = -vx;
        } else if (check_collision(&ball, &ai)) {
            vx = -vx;
        }

        // Score handling
        if (ball.x <= 0) {
            ai.score++;
            reset_ball(&ball);
        } else if (ball.x >= WIDTH - 1) {
            player.score++;
            reset_ball(&ball);
        }
    }

    endwin(); // End ncurses mode
    return 0;
}