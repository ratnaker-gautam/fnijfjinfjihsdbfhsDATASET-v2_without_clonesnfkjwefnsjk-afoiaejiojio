//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_COUNT 40

char screen[HEIGHT][WIDTH + 1]; // Game screen
int paddle_x;                   // Paddle x position
int ball_x, ball_y;             // Ball position
int ball_dx, ball_dy;           // Ball direction
int bricks[BRICK_COUNT][2];     // Bricks positions
int score;                      // Player score
int game_running;               // Game state

void init_game() {
    // Initialize game variables
    paddle_x = WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dx = 1; // Ball moving right
    ball_dy = -1; // Ball moving up
    score = 0;
    game_running = 1;

    // Create bricks
    int count = 0;
    for (int i = 1; i < 5; i++) {
        for (int j = 0; j < WIDTH / 2 - 1; j++) {
            if (count < BRICK_COUNT) {
                bricks[count][0] = j * 2 + 1; // x pos
                bricks[count][1] = i;         // y pos
                count++;
            }
        }
    }
}

void draw_screen() {
    // Clear screen
    printf("\033[H\033[J");
    // Draw paddle
    for (int i = 0; i < WIDTH; i++) {
        screen[HEIGHT - 1][i] = ' ';
    }
    screen[HEIGHT - 1][paddle_x] = '=';
    screen[HEIGHT - 1][paddle_x - 1] = '=';
    screen[HEIGHT - 1][paddle_x + 1] = '=';

    // Draw ball
    screen[ball_y][ball_x] = 'O';

    // Draw bricks
    for (int i = 0; i < BRICK_COUNT; i++) {
        if (bricks[i][0] != -1) {
            screen[bricks[i][1]][bricks[i][0]] = '#';
        }
    }

    // Draw screen
    for (int y = 0; y < HEIGHT; y++) {
        screen[y][WIDTH] = '\0'; // Null-terminate each line
        printf("%s\n", screen[y]);
    }
    printf("Score: %d\n", score);
}

void update_ball() {
    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) ball_dx = -ball_dx; // Bounce off sides
    if (ball_y <= 0) ball_dy = -ball_dy; // Bounce off top
    if (ball_y >= HEIGHT - 1) game_running = 0; // Game over

    // Ball collision with paddle
    if (ball_y == HEIGHT - 2 && (ball_x == paddle_x || ball_x == paddle_x + 1 || ball_x == paddle_x - 1)) {
        ball_dy = -ball_dy; 
    }

    // Ball collision with bricks
    for (int i = 0; i < BRICK_COUNT; i++) {
        if (bricks[i][0] != -1 && ball_x == bricks[i][0] && ball_y == bricks[i][1]) {
            ball_dy = -ball_dy; // Bounce
            bricks[i][0] = -1; // Remove brick
            score += 10; // Increase score
        }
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

void process_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle_x > 1) paddle_x--; // Move left
        if (c == 'd' && paddle_x < WIDTH - 2) paddle_x++; // Move right
        if (c == 'q') game_running = 0; // Quit
    }
}

int main() {
    init_game();
    while (game_running) {
        memset(screen, ' ', sizeof(screen)); // Clear the screen buffer
        process_input();
        update_ball();
        draw_screen();
        usleep(100000); // Control the speed of the game
    }
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}