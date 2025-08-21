//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: multi-threaded
#include <ncurses.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 3
#define BRICK_COLS 10

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    bool present;
} Brick;

Brick bricks[BRICK_ROWS][BRICK_COLS];
Ball ball;
Paddle paddle;
bool game_running = true;

void initialize_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1; 
    ball.dy = 1;

    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 1;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].present = true;
        }
    }
}

void draw_ball() {
    mvaddch(ball.y, ball.x, 'O');
}

void draw_paddle() {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }
}

void draw_bricks() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].present) {
                mvaddch(i + 1, j * 4 + 2, '#');
            }
        }
    }
}

void *update_ball(void *arg) {
    while (game_running) {
        ball.x += ball.dx;
        ball.y += ball.dy;

        // Ball collision with walls
        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            ball.dx = -ball.dx;
        }
        if (ball.y <= 0) {
            ball.dy = -ball.dy;
        }

        // Ball collision with paddle
        if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
            ball.dy = -ball.dy;
        }

        // Ball collision with bricks
        if (ball.y < HEIGHT - 1) {
            for (int i = 0; i < BRICK_ROWS; i++) {
                for (int j = 0; j < BRICK_COLS; j++) {
                    if (bricks[i][j].present) {
                        if (ball.y == i + 1 && ball.x >= j * 4 + 2 && ball.x < j * 4 + 5) {
                            bricks[i][j].present = false;
                            ball.dy = -ball.dy;
                        }
                    }
                }
            }
        }

        // Ball out of bounds
        if (ball.y >= HEIGHT) {
            game_running = false; // End the game
        }
        
        usleep(100000); // Sleep for smoother movement
    }
    return NULL;
}

void *handle_input(void *arg) {
    while (game_running) {
        int ch = getch();
        if (ch == 'q') {
            game_running = false; // Quit the game
        } else if (ch == KEY_LEFT) {
            if (paddle.x > 0)
                paddle.x--;
        } else if (ch == KEY_RIGHT) {
            if (paddle.x < WIDTH - PADDLE_WIDTH)
                paddle.x++;
        }
    }
    return NULL;
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    nodelay(stdscr, TRUE);

    initialize_game();

    pthread_t ball_thread, input_thread;
    pthread_create(&ball_thread, NULL, update_ball, NULL);
    pthread_create(&input_thread, NULL, handle_input, NULL);

    while (game_running) {
        clear();
        draw_bricks();
        draw_ball();
        draw_paddle();
        refresh();
        usleep(50000); // Control game speed
    }

    pthread_join(ball_thread, NULL);
    pthread_join(input_thread, NULL);

    endwin(); // End the ncurses session
    return 0;
}