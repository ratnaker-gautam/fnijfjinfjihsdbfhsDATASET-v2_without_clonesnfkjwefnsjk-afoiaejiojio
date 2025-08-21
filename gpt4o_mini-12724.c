//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLUMNS 6

char screen[HEIGHT][WIDTH];
int bricks[BRICK_ROWS][BRICK_COLUMNS];
int paddle_x;
int ball_x, ball_y;
int ball_dx, ball_dy;
int score = 0;
int game_over = 0;

void setup() {
    memset(screen, ' ', sizeof(screen));
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            bricks[i][j] = 1; // 1 represents an intact brick
        }
    }
    paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dx = 1;
    ball_dy = -1;
    score = 0;
}

void draw() {
    system("clear");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (screen[i][j] == '*') {
                printf("\033[31m*\033[0m"); // Print bricks in red
            } else if (screen[i][j] == '=') {
                printf("\033[34m=\033[0m"); // Print paddle in blue
            } else if (screen[i][j] == 'O') {
                printf("\033[33mO\033[0m"); // Print ball in yellow
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

void update_screen() {
    memset(screen, ' ', sizeof(screen));
    
    // Draw bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            if (bricks[i][j]) {
                screen[i + 2][j * 5 + 1] = '*'; // 1 column wide
            }
        }
    }
    
    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle_x + i < WIDTH) {
            screen[HEIGHT - 1][paddle_x + i] = '=';
        }
    }
    
    // Draw ball
    screen[ball_y][ball_x] = 'O';
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    }
    
    // Collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
        score++;
    }
    
    // Collision with bricks
    if (ball_y < HEIGHT - 1) {
        if (bricks[ball_y / 3][ball_x / 5] == 1) {
            bricks[ball_y / 3][ball_x / 5] = 0;
            ball_dy = -ball_dy;
            score += 10; // Increase score for breaking brick
        }
    }

    // Game over condition
    if (ball_y >= HEIGHT) {
        game_over = 1;
    }
}

void handle_input() {
    if (kbhit()) {
        char input = getchar();
        if (input == 'a' && paddle_x > 0) {
            paddle_x--;
        } else if (input == 'd' && paddle_x < WIDTH - PADDLE_WIDTH) {
            paddle_x++;
        } else if (input == 'q') {
            game_over = 1; // Quit game
        }
    }
}

int main() {
    setup();
    
    while (!game_over) {
        update_screen();
        draw();
        handle_input();
        update_ball();
        usleep(100000); // Sleep for a while
    }
    
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}