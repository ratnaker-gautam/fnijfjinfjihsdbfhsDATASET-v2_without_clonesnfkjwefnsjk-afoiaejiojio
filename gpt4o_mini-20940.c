//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: all-encompassing
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initialize();
void cleanup();
void draw(Ball *ball, Paddle *player, Paddle *ai);
void move_ball(Ball *ball, Paddle *player, Paddle *ai);
void update_ai(Paddle *ai, Ball *ball);
void reset_game(Ball *ball, Paddle *player, Paddle *ai);

int main() {
    Ball ball;
    Paddle player, ai;
    int input;

    initialize();
    reset_game(&ball, &player, &ai);

    while (1) {
        clear();
        draw(&ball, &player, &ai);
        refresh();

        timeout(100);
        input = getch();
        switch (input) {
            case 'w':
                if (player.y > 0) {
                    player.y--;
                }
                break;
            case 's':
                if (player.y < HEIGHT - PADDLE_HEIGHT) {
                    player.y++;
                }
                break;
            case 'q':
                cleanup();
                return 0;
            default:
                break;
        }

        move_ball(&ball, &player, &ai);
        update_ai(&ai, &ball);
    }

    cleanup();
    return 0;
}

void initialize() {
    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(0);
}

void cleanup() {
    endwin();
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    mvaddch(ball->y, ball->x, BALL_CHAR);
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player->y + i, player->x, PADDLE_CHAR);
        mvaddch(ai->y + i, ai->x, PADDLE_CHAR);
    }
}

void move_ball(Ball *ball, Paddle *player, Paddle *ai) {
    static int ball_dx = 1;
    static int ball_dy = 1;

    ball->x += ball_dx;
    ball->y += ball_dy;

    if (ball->y >= HEIGHT - 1 || ball->y <= 0) {
        ball_dy *= -1; // Bounce off top/bottom
    }

    if (ball->x == player->x + PADDLE_WIDTH && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        ball_dx *= -1; // Bounce off player's paddle
    } else if (ball->x == ai->x && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        ball_dx *= -1; // Bounce off AI's paddle
    } else if (ball->x >= WIDTH) {
        reset_game(ball, player, ai); // AI scores
    } else if (ball->x < 0) {
        reset_game(ball, player, ai); // Player scores
    }
}

void update_ai(Paddle *ai, Ball *ball) {
    // Simple AI that follows the ball
    if (ball->y < ai->y) {
        if (ai->y > 0) {
            ai->y--;
        }
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        if (ai->y < HEIGHT - PADDLE_HEIGHT) {
            ai->y++;
        }
    }
}

void reset_game(Ball *ball, Paddle *player, Paddle *ai) {
    player->x = 0;
    player->y = (HEIGHT - PADDLE_HEIGHT) / 2;
    ai->x = WIDTH - 1;
    ai->y = (HEIGHT - PADDLE_HEIGHT) / 2;
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}