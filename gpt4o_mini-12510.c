//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Cyberpunk
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define NUM_BLOCKS 20
#define BLOCK_WIDTH 5
#define BLOCK_HEIGHT 2

typedef struct {
    int x, y;
    int w, h;
} Paddle;

typedef struct {
    int x, y;
    int w, h;
    int active;
} Block;

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

Paddle paddle;
Ball ball;
Block blocks[NUM_BLOCKS];

void initialize_game() {
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 1;
    paddle.w = PADDLE_WIDTH;
    paddle.h = 1;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dirX = 1;  // right
    ball.dirY = -1; // up

    for (int i = 0; i < NUM_BLOCKS; i++) {
        blocks[i].x = (i % 8) * BLOCK_WIDTH;
        blocks[i].y = (i / 8) * BLOCK_HEIGHT;
        blocks[i].w = BLOCK_WIDTH;
        blocks[i].h = BLOCK_HEIGHT;
        blocks[i].active = 1;
    }
}

void draw_paddle() {
    mvhline(paddle.y, paddle.x, ' ', paddle.w);
    mvaddch(paddle.y, paddle.x, '|');
    for (int i = 1; i < paddle.w - 1; i++) {
        addch('-');
    }
    addch('|');
}

void draw_ball() {
    mvaddch(ball.y, ball.x, 'O');
}

void draw_blocks() {
    for (int i = 0; i < NUM_BLOCKS; i++) {
        if (blocks[i].active) {
            for (int r = 0; r < blocks[i].h; r++) {
                mvhline(blocks[i].y + r, blocks[i].x, '#', blocks[i].w);
            }
        }
    }
}

void update_ball() {
    ball.x += ball.dirX;
    ball.y += ball.dirY;

    // Bounce off walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dirX *= -1;
    }

    if (ball.y <= 0) {
        ball.dirY *= -1;
    }

    // Paddle collision
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + paddle.w) {
        ball.dirY *= -1;
    }

    // Block collision
    for (int i = 0; i < NUM_BLOCKS; i++) {
        if (blocks[i].active && ball.y >= blocks[i].y && ball.y < blocks[i].y + blocks[i].h &&
            ball.x >= blocks[i].x && ball.x < blocks[i].x + blocks[i].w) {
            blocks[i].active = 0; // Deactivate block
            ball.dirY *= -1; // Bounce back
            break;
        }
    }

    if (ball.y >= HEIGHT) {
        // Game Over
        mvprintw(HEIGHT / 2, (WIDTH - 10) / 2, "Game Over!");
        refresh();
        getch();
        exit(0);
    }
}

int main() {
    // Initialize ncurses
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    srand(time(0));

    initialize_game();

    while (1) {
        clear();
        draw_blocks();
        draw_paddle();
        draw_ball();
        update_ball();
        
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x++;
        }

        refresh();
        usleep(50000); // Delay for game speed
    }

    endwin();
    return 0;
}