//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 10

char grid[HEIGHT][WIDTH];
int ball_x, ball_y;
int ball_dir_x = 1, ball_dir_y = -1;
int paddle_x;
int score = 0;

struct termios orig_termios;

void enable_raw_mode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}

void clear_screen() {
    printf("\033[H\033[J");
}

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i < BRICK_ROWS && j % 4 != 0) {
                grid[i][j] = '#'; // Create bricks
            } else {
                grid[i][j] = ' ';
            }
        }
    }
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;
    paddle_x = WIDTH / 2 - 3;
}

void draw() {
    clear_screen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball_y && j == ball_x) {
                printf("O"); // Ball
            } else if (i == HEIGHT - 1 && j >= paddle_x && j < paddle_x + 6) {
                printf("-"); // Paddle
            } else {
                printf("%c", grid[i][j]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt;
    tcgetattr(0, &oldt);
    struct termios newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_ball() {
    // Move the ball
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Collision with wall
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x *= -1; // Bounce off the wall
    }
    if (ball_y <= 0) {
        ball_dir_y *= -1; // Bounce off the ceiling
    }

    // Collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + 6) {
        ball_dir_y *= -1; // Bounce off the paddle
        score++;
    }

    // Collision with bricks
    if (ball_y < BRICK_ROWS) {
        if (grid[ball_y][ball_x] == '#') {
            grid[ball_y][ball_x] = ' '; // Remove brick
            ball_dir_y *= -1; // Bounce off the brick
            score += 5; // Increase score
        }
    }

    // Game over if the ball falls below the paddle
    if (ball_y >= HEIGHT) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
}

void update_paddle(char direction) {
    if (direction == 'a' && paddle_x > 0) {
        paddle_x--;
    } else if (direction == 'd' && paddle_x < WIDTH - 6) {
        paddle_x++;
    }
}

int main() {
    enable_raw_mode();
    initialize_grid();

    while (1) {
        draw();
        usleep(100000); // Control speed
        
        if (kbhit()) {
            char c = getchar();
            if (c == 'a' || c == 'd') {
                update_paddle(c);
            } else if (c == 'q') {
                break; // Quit the game
            }
        }
        
        update_ball();
    }

    disable_raw_mode();
    return 0;
}