//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define BOTTOM ' '

char grid[HEIGHT][WIDTH];
int paddle_pos;
int ball_pos_x, ball_pos_y;
int ball_dir_x, ball_dir_y;
int score = 0;

struct termios original_termios;

void init_terminal() {
    tcgetattr(STDIN_FILENO, &original_termios);
    struct termios new_termios = original_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
}

int kbhit() {
    int ch;
    struct termios oldt, newt;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, 0);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void init_game() {
    paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
    
    // Initialize ball position and direction
    ball_pos_x = WIDTH / 2;
    ball_pos_y = HEIGHT - 2;
    ball_dir_x = 1;
    ball_dir_y = -1;

    // Initialize game grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1) {
                grid[i][j] = BOTTOM; // Bottom row
            } else if (i < BRICK_ROWS && j % 4 == 0) {
                grid[i][j] = '#'; // Create bricks
            } else {
                grid[i][j] = ' ';
            }
        }
    }
}

void draw() {
    system("clear");
    printf("Sherlock Holmes Breakout Game\n");
    printf("Score: %d\n", score);
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if ((i == HEIGHT - 1) && (j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH)) {
                printf("="); // Draw paddle
            } else if (i == ball_pos_y && j == ball_pos_x) {
                printf("O"); // Draw ball
            } else {
                printf("%c", grid[i][j]);
            }
        }
        printf("\n");
    }
}

void update() {
    // Move the ball
    ball_pos_x += ball_dir_x;
    ball_pos_y += ball_dir_y;

    // Ball collision with walls
    if (ball_pos_x <= 0 || ball_pos_x >= WIDTH - 1) {
        ball_dir_x = -ball_dir_x;
    }
    if (ball_pos_y <= 0) {
        ball_dir_y = -ball_dir_y;
    }
    
    // Ball collision with paddle
    if (ball_pos_y == HEIGHT - 2 && ball_pos_x >= paddle_pos && ball_pos_x < paddle_pos + PADDLE_WIDTH) {
        ball_dir_y = -ball_dir_y;
        score += 10;
    }
    // Ball collision with bricks
    if (ball_pos_y < BRICK_ROWS && grid[ball_pos_y][ball_pos_x] == '#') {
        grid[ball_pos_y][ball_pos_x] = ' '; // Clear the brick
        ball_dir_y = -ball_dir_y;
        score += 20;
    }
    
    // Ball falling out
    if (ball_pos_y >= HEIGHT) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
}

void control_paddle() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && paddle_pos > 0) {
            paddle_pos--;
        }
        else if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) {
            paddle_pos++;
        }
    }
}

int main() {
    init_terminal();
    srand(time(NULL));
    
    init_game();
    
    while (1) {
        draw();
        control_paddle();
        update();
        usleep(100000); // Control game speed
    }

    reset_terminal();
    return 0;
}