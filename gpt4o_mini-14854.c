//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <ncurses.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_CHAR '#'
#define BALL_CHAR 'O'
#define AI_PADDLE_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int size;
} Paddle;

void setup();
void draw(Ball *ball, Paddle *player, Paddle *ai);
void update(Ball *ball, Paddle *player, Paddle *ai);
int kbhit();
int getch_nonblock();
void input(Paddle *player);
void ai_logic(Paddle *ai, Ball *ball);

int main() {
    setup();

    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, HEIGHT / 2 - 1, 3}; // Player paddle
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - 1, 3}; // AI paddle

    int dx = 1, dy = 1; // Ball direction

    while (1) {
        ball.x += dx;
        ball.y += dy;

        // Bounce off top and bottom walls
        if (ball.y <= 0 || ball.y >= HEIGHT - 1)
            dy *= -1;

        // Bounce off paddles
        if ((ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + player.size) ||
            (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + ai.size)) {
            dx *= -1;
        }

        // Reset if ball goes off left or right
        if (ball.x < 0 || ball.x > WIDTH) {
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2;
            dx = (dx > 0) ? 1 : -1; // Reset direction
            dy = (dy > 0) ? 1 : -1; // Reset direction
        }

        ai_logic(&ai, &ball);
        input(&player);
        draw(&ball, &player, &ai);
        usleep(50000); // Control speed of the game
    }

    return 0;
}

void setup() {
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
}

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    clear();

    // Draw player paddle
    for (int i = 0; i < player->size; i++)
        mvaddch(player->y + i, player->x, PADDLE_CHAR);

    // Draw AI paddle
    for (int i = 0; i < ai->size; i++)
        mvaddch(ai->y + i, ai->x, PADDLE_CHAR);

    // Draw ball
    mvaddch(ball->y, ball->x, BALL_CHAR);

    refresh();
}

void input(Paddle *player) {
    int ch = getch();
    if (ch == 'w' && player->y > 0) player->y--; // Move up
    if (ch == 's' && player->y + player->size < HEIGHT) player->y++; // Move down
}

void ai_logic(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        if (ai->y > 0)
            ai->y -= AI_PADDLE_SPEED; // Move AI up
    } else if (ball->y > ai->y + ai->size - 1) {
        if (ai->y + ai->size < HEIGHT)
            ai->y += AI_PADDLE_SPEED; // Move AI down
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int getch_nonblock() {
    return (kbhit() ? getchar() : -1);
}