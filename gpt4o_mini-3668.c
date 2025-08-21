//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_SYMBOL 'O'
#define BRICK_SYMBOL '#'

int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_x = WIDTH / 2;
int ball_y = HEIGHT - 2;
int ball_dx = 1;
int ball_dy = -1;
int bricks[8][5] = {0}; // 8 rows, 5 columns of bricks
int score = 0;

void setup_bricks() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 5; j++) {
            bricks[i][j] = 1; // All bricks are set initially
        }
    }
}

void draw() {
    system("clear"); // Clear the terminal
    // Draw top border
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    // Draw game area
    for (int y = 0; y < HEIGHT; y++) {
        printf("#"); // Left border
        for (int x = 0; x < WIDTH; x++) {
            if (y == ball_y && x == ball_x) {
                printf("%c", BALL_SYMBOL); // Draw ball
            } else if (y == HEIGHT - 1 && x >= paddle_pos && x < paddle_pos + PADDLE_WIDTH) {
                printf("-"); // Draw paddle
            } else if (bricks[y / 2][x / (WIDTH / 5)] == 1 && y < 8) {
                printf("%c", BRICK_SYMBOL); // Draw brick
            } else {
                printf(" "); // Empty space
            }
        }
        printf("#\n"); // Right border
    }

    // Draw bottom border
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\nScore: %d\n", score);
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

void update() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx;
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
    }
    if (ball_y >= HEIGHT - 1) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
    
    // Check paddle collision
    if ((ball_y == HEIGHT - 2) && (ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH)) {
        ball_dy = -ball_dy;
    }

    // Check brick collision
    if (ball_y < 8 && bricks[ball_y / 2][ball_x / (WIDTH / 5)] == 1) {
        bricks[ball_y / 2][ball_x / (WIDTH / 5)] = 0; // Break the brick
        ball_dy = -ball_dy; // Reverse ball direction
        score += 10; // Increase score
    }
}

int main() {
    setup_bricks();
    
    while (1) {
        draw();
        update();
        
        // Move paddle
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && paddle_pos > 0) {
                paddle_pos--;
            } else if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) {
                paddle_pos++;
            }
        }

        usleep(50000); // Control frame rate
    }

    return 0;
}