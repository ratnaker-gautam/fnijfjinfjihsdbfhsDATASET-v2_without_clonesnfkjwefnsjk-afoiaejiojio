//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define PADDLE_WIDTH 7
#define BRICK '#'
#define EMPTY ' '
#define BALL 'O'
#define PADDLE '='

char map[HEIGHT][WIDTH];
int ball_x, ball_y;
int ball_dir_x, ball_dir_y;
int paddle_x;

void set_cursor_position(int x, int y) {
    printf("\033[%d;%dH", y + 1, x + 1);
}

void clear_screen() {
    printf("\033[H\033[J");
}

void initialize_game() {
    // Initialize map with empty spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = EMPTY;
        }
    }

    // Set up bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (j < WIDTH / BRICK_COLS) {
                map[i][j * 4 + 1] = BRICK;
                map[i][j * 4 + 2] = BRICK;
                map[i][j * 4 + 3] = BRICK;
            }
        }
    }

    // Initialize ball and paddle position
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;
    ball_dir_x = 1;  // Move to the right
    ball_dir_y = -1; // Move upwards
    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;

    // Display the initial game state
    clear_screen();
    set_cursor_position(0, 0);
}

void draw_game() {
    // Draw the game map
    clear_screen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(map[i][j]);
        }
        putchar('\n');
    }
    // Draw the paddle
    for (int j = 0; j < PADDLE_WIDTH; j++) {
        map[HEIGHT - 1][paddle_x + j] = PADDLE;
    }
    // Draw the ball
    map[ball_y][ball_x] = BALL;
    set_cursor_position(ball_x, ball_y);
    putchar(BALL);
    set_cursor_position(paddle_x, HEIGHT - 1);
    for (int j = 0; j < PADDLE_WIDTH; j++) {
        putchar(PADDLE);
    }
    set_cursor_position(0, HEIGHT);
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

void move_paddle(int direction) {
    if (direction == -1 && paddle_x > 0) {
        paddle_x--;
    } else if (direction == 1 && paddle_x < WIDTH - PADDLE_WIDTH) {
        paddle_x++;
    }
}

void update_ball() {
    // Reset ball position if it falls below the paddle
    if (ball_y >= HEIGHT) {
        ball_x = WIDTH / 2;
        ball_y = HEIGHT - 3;
    }

    // Move the ball
    map[ball_y][ball_x] = EMPTY; // Clear old position
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Check wall collisions
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x *= -1; // Bounce off
    }
    if (ball_y <= 0) {
        ball_dir_y *= -1; // Bounce off the ceiling
    } else if (ball_y >= HEIGHT - 2) {
        // Check if hit paddle
        if (ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
            ball_dir_y *= -1; // Bounce off paddle
        } else {
            ball_y = HEIGHT; // Ball falls below paddle
        }
    }

    // Check brick collisions
    if (ball_y < BRICK_ROWS && map[ball_y][ball_x] == BRICK) {
        map[ball_y][ball_x] = EMPTY;
        ball_dir_y *= -1; // Bounce off brick
    }
}

int main() {
    initialize_game();

    while (1) {
        draw_game();
        usleep(100000); // Delay to control game speed

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                move_paddle(-1); // Move left
            } else if (ch == 'd') {
                move_paddle(1);  // Move right
            } else if (ch == 'q') {
                break; // Quit game
            }
        }
        update_ball();
    }

    return 0;
}