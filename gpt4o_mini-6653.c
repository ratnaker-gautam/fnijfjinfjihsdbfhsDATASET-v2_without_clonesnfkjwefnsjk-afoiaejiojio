//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4

typedef struct {
    int x, y;
    int dir_x, dir_y;
} Ball;

typedef struct {
    int y;
    int score;
} Paddle;

Ball ball;
Paddle player, ai;

void init();
void draw();
void update();
int kbhit();
void move_player(int dir);
void move_ai();
void reset_ball();

int main() {
    init();
    while (1) {
        draw();
        update();
        usleep(100000); // Control game speed
        if (kbhit()) {
            char c = getchar();
            if (c == 'q') break; // Press 'q' to quit
            if (c == 'w') move_player(-1);
            if (c == 's') move_player(1);
        }
    }
    endwin();
    return 0;
}

void init() {
    initscr(); // Initialize ncurses
    noecho();   // Don't display pressed keys
    cbreak();   // Disable line buffering
    nodelay(stdscr, TRUE); // Non-blocking input
    curs_set(0); // Hide the cursor
    
    player.y = HEIGHT / 2;
    player.score = 0;

    ai.y = HEIGHT / 2;
    ai.score = 0;

    reset_ball();
}

void draw() {
    clear();
    mvprintw(0, 0, "Player Score: %d  AI Score: %d", player.score, ai.score);

    for (int i = 0; i < HEIGHT; i++) {
        mvaddch(i + 1, 0, '|'); // Player paddle
        mvaddch(i + 1, WIDTH - 1, '|'); // AI paddle
    }

    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (player.y + i < HEIGHT)
            mvaddch(player.y + i + 1, 0, '#');
        if (ai.y + i < HEIGHT)
            mvaddch(ai.y + i + 1, WIDTH - 1, '#');
    }

    mvaddch(ball.y + 1, ball.x, 'O');

    refresh();
}

void update() {
    ball.x += ball.dir_x;
    ball.y += ball.dir_y;

    // Ball collision with top and bottom
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dir_y = -ball.dir_y;
    }

    // Ball collision with paddles
    if (ball.x == 0 && (ball.y >= player.y && ball.y <= player.y + PADDLE_HEIGHT - 1)) {
        ball.dir_x = -ball.dir_x;
    } else if (ball.x == WIDTH - 1 && (ball.y >= ai.y && ball.y <= ai.y + PADDLE_HEIGHT - 1)) {
        ball.dir_x = -ball.dir_x;
    } else if (ball.x <= 0) {
        ai.score++;
        reset_ball();
    } else if (ball.x >= WIDTH - 1) {
        player.score++;
        reset_ball();
    }

    move_ai();
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_player(int dir) {
    if (player.y + dir >= 0 && player.y + dir <= HEIGHT - PADDLE_HEIGHT) {
        player.y += dir;
    }
}

void move_ai() {
    int target_y = ball.y - PADDLE_HEIGHT / 2;

    if (ai.y < target_y && ai.y + PADDLE_HEIGHT < HEIGHT) {
        ai.y++;
    } else if (ai.y > target_y) {
        ai.y--;
    }
}

void reset_ball() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dir_x = (rand() % 2 == 0) ? 1 : -1;
    ball.dir_y = (rand() % 2 == 0) ? 1 : -1;
}