//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: thoughtful
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_SIZE 4
#define BALL_SYMBOL 'O'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init();
void draw(Ball *ball, Paddle *player, Paddle *ai);
void update_ball(Ball *ball, Paddle *player, Paddle *ai);
void update_ai(Paddle *ai, Ball *ball);
void cleanup();

int main() {
    init();

    Ball ball = { WIDTH / 2, HEIGHT / 2 };
    Paddle player = { 2, HEIGHT / 2 - PADDLE_SIZE / 2 };
    Paddle ai = { WIDTH - 3, HEIGHT / 2 - PADDLE_SIZE / 2 };
    int ball_direction_x = 1; // 1 = right, -1 = left
    int ball_direction_y = 1; // 1 = down, -1 = up

    while (1) {
        // Manage Input
        int ch = getch();
        if (ch == 'q') break;
        if (ch == 'w' && player.y > 0) player.y--;
        if (ch == 's' && player.y < HEIGHT - PADDLE_SIZE) player.y++;

        // Update AI Position
        update_ai(&ai, &ball);

        // Update Ball Position
        ball.x += ball_direction_x;
        ball.y += ball_direction_y;

        // Check for collisions
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ball_direction_y *= -1; // Bounce off top/bottom
        }
        
        if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_SIZE) {
            ball_direction_x = 1; // Bounce off player's paddle
        }
        
        if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_SIZE) {
            ball_direction_x = -1; // Bounce off AI's paddle
        }

        // If the ball goes out of bounds
        if (ball.x < 0 || ball.x >= WIDTH) {
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2; // Reset ball position
        }

        draw(&ball, &player, &ai);
        usleep(100000); // Control game speed
    }

    cleanup();
    return 0;
}

void init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(FALSE);
    refresh();
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    clear();
    mvprintw(ball->y, ball->x, "%c", BALL_SYMBOL);
    for (int i = 0; i < PADDLE_SIZE; i++) {
        mvprintw(player->y + i, player->x, "|");
        mvprintw(ai->y + i, ai->x, "|");
    }
    refresh();
}

void update_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        if (ai->y > 0) ai->y--; // Move up
    } else if (ball->y > ai->y + PADDLE_SIZE - 1) {
        if (ai->y < HEIGHT - PADDLE_SIZE) ai->y++; // Move down
    }
}

void cleanup() {
    endwin();
}