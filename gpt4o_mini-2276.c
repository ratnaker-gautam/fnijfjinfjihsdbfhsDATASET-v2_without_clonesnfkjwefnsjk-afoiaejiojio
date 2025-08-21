//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 8

char screen[HEIGHT][WIDTH + 1];
int bricks[BRICK_ROWS][BRICK_COLS];

int paddle_x;
int ball_x, ball_y;
int ball_dx, ball_dy;

void setup() {
    memset(screen, ' ', sizeof(screen));
    
    // Create bricks
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            bricks[r][c] = 1; // 1 means brick exists
        }
    }
    
    // Initialize paddle position
    paddle_x = WIDTH / 2 - 2;

    // Initialize ball position and direction
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dx = 1; // Ball moves right
    ball_dy = -1; // Ball moves up
}

void draw() {
    system("clear");
    // Update screen
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            screen[r][c] = ' ';
        }
    }
    
    // Draw bricks
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (bricks[r][c]) {
                screen[r + 1][c * 5 + 1] = '#'; // Place brick
            }
        }
    }
    
    // Draw paddle
    for (int i = 0; i < 5; i++) {
        screen[HEIGHT - 1][paddle_x + i] = '=';
    }
    
    // Draw ball
    screen[ball_y][ball_x] = 'O';

    // Print screen
    for (int r = 0; r < HEIGHT; r++) {
        printf("%s\n", screen[r]);
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= ~ECHO;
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

void update() {
    // Move the ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx; // Bounce off side walls
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Bounce off top wall
    }

    // Ball collision with paddle
    if (ball_y == HEIGHT - 1 && (ball_x >= paddle_x && ball_x < paddle_x + 5)) {
        ball_dy = -ball_dy; // Bounce off paddle
    }

    // Ball collision with bricks
    if (bricks[ball_y / 4][ball_x / 5]) {
        bricks[ball_y / 4][ball_x / 5] = 0; // Remove brick
        ball_dy = -ball_dy; // Bounce off brick
    }

    // Ball falls below the paddle
    if (ball_y >= HEIGHT) {
        printf("Game Over!\n");
        exit(0);
    }
}

void move_paddle(int dir) {
    paddle_x += dir;
    if (paddle_x < 0) paddle_x = 0;
    if (paddle_x > WIDTH - 5) paddle_x = WIDTH - 5;
}

int main() {
    setup();
    
    while (1) {
        draw();
        update();
        
        if (kbhit()) {
            char c = getchar();
            if (c == 'a') move_paddle(-2);
            if (c == 'd') move_paddle(2);
            if (c == 'q') break; // Quit game
        }
        usleep(100000); // Delay to slow down the game
    }
    
    return 0;
}