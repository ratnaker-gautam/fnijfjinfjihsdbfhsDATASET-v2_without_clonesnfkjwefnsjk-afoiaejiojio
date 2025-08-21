//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7

int ball_x, ball_y;
int ball_dx = 1, ball_dy = 1;
int paddle_x;
int bricks[WIDTH];
int score = 0;
int game_over = 0;

void setup() {
    // Initialize ball position in the middle
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    
    // Initialize paddle position
    paddle_x = (WIDTH - PADDLE_WIDTH) / 2;

    // Initialize bricks
    for (int i = 0; i < WIDTH; i++) {
        bricks[i] = 1; // Each brick is present initially
    }
}

void draw() {
    system("clear");
    // Draw bricks
    for (int i = 0; i < WIDTH; i++) {
        if (bricks[i]) {
            printf("#");
        } else {
            printf(" ");
        }
    }
    printf("\n");

    // Draw ball
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball_y && j == ball_x) {
                printf("O");
            } else if (i == HEIGHT - 1 && j >= paddle_x && j < paddle_x + PADDLE_WIDTH) {
                printf("-");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("Score: %d\n", score);
    if (game_over) {
        printf("Game Over! Your score: %d\n", score);
    }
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
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle_x > 0) {
            paddle_x--;
        } else if (c == 'd' && paddle_x < WIDTH - PADDLE_WIDTH) {
            paddle_x++;
        } else if (c == 'q') {
            game_over = 1;
        }
    }
}

void logic() {
    // Move the ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check collisions
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx *= -1; // Bounce off the walls
    }
    if (ball_y <= 0) {
        ball_dy *= -1; // Bounce off the top
    }
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dy *= -1; // Bounce off the paddle
        score += 1; // Increase the score
    }
    if (ball_y >= HEIGHT) {
        game_over = 1; // Ball fell below the paddle
    }

    // Check for brick hits
    if (ball_y == 0) {
        for (int i = 0; i < WIDTH; i++) {
            if (ball_x == i && bricks[i]) {
                bricks[i] = 0; // Remove the brick
                ball_dy *= -1; // Bounce the ball
                score += 5; // Increase score for breaking a brick
            }
        }
    }
}

int main() {
    setup();
    while (!game_over) {
        draw();
        input();
        logic();
        usleep(100000); // Sleep for a bit to make it playable
    }
    return 0;
}