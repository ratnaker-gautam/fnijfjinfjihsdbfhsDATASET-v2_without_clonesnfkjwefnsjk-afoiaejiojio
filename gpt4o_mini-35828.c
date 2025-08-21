//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char grid[HEIGHT][WIDTH];
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;
int paddle_x;
int bricks[BRICK_ROWS][BRICK_COLS];

void setup() {
    // Initialize grid
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = ' ';
    
    // Setup paddle
    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;

    // Setup bricks
    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            bricks[i][j] = 1; // 1 means brick exists

    // Setup ball
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 3;
}

void draw() {
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball_y && j == ball_x)
                printf("O"); // Draw ball
            else if (i == HEIGHT - 1 && j >= paddle_x && j < paddle_x + PADDLE_WIDTH)
                printf("="); // Draw paddle
            else if (i < BRICK_ROWS && bricks[i][j] == 1)
                printf("#"); // Draw bricks
            else
                printf(" ");
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    int c = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update_ball() {
    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx *= -1; // Reflect ball on horizontal walls
    }
    if (ball_y <= 0) {
        ball_dy *= -1; // Reflect ball on top wall
    } else if (ball_y >= HEIGHT - 1) {
        printf("Game Over!\n");
        exit(0); // Ball fell below the paddle
    }

    // Ball collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy *= -1; // Reflect ball on paddle
    }

    // Ball collision with bricks
    if (ball_y < BRICK_ROWS) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[ball_y][j] == 1 && ball_x == j) {
                bricks[ball_y][j] = 0; // Remove brick
                ball_dy *= -1;         // Reflect ball
                return;
            }
        }
    }
}

void update_paddle(char direction) {
    if (direction == 'a' && paddle_x > 0) {
        paddle_x -= 2; // Move left
    } else if (direction == 'd' && paddle_x < WIDTH - PADDLE_WIDTH) {
        paddle_x += 2; // Move right
    }
}

void game_loop() {
    if (kbhit()) {
        char input = getchar();
        if (input == 'a' || input == 'd') {
            update_paddle(input);
        } else if (input == 'q') {
            exit(0);
        }
    }
    update_ball();
    draw();
    usleep(100000); // Sleep for a short duration
    game_loop(); // Recursive call
}

int main() {
    setup();
    game_loop();
    return 0;
}