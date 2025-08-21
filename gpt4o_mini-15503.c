//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 15
#define BRICK_ROWS 3
#define BRICK_COLS 10

char screen[HEIGHT][WIDTH + 1];
int paddle_pos;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;
int bricks[BRICK_ROWS][BRICK_COLS];
int score = 0;

void initialize_game() {
    paddle_pos = WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j] = 1; // All bricks are alive
        }
    }
}

void draw_screen() {
    // Clear the screen
    printf("\033[H\033[J");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x >= paddle_pos && x < paddle_pos + 3) {
                screen[y][x] = '=';
            } else if (y == ball_y && x == ball_x) {
                screen[y][x] = 'O';
            } else if (y < BRICK_ROWS && bricks[y][x / 3]) {
                screen[y][x] = '#';
            } else {
                screen[y][x] = ' ';
            }
        }
        screen[y][WIDTH] = '\0'; // null-terminate the string
        printf("%s\n", screen[y]);
    }
    
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void game_loop() {
    while (1) {
        draw_screen();

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && paddle_pos > 0) {
                paddle_pos -= 1;
            } else if (ch == 'd' && paddle_pos < WIDTH - 3) {
                paddle_pos += 1;
            } else if (ch == 'q') {
                break; // Quit the game
            }
        }

        ball_x += ball_dx;
        ball_y += ball_dy;

        // Ball collision with walls
        if (ball_x <= 0 || ball_x >= WIDTH - 1) {
            ball_dx = -ball_dx;
        }
        if (ball_y <= 0) {
            ball_dy = -ball_dy;
        }

        // Ball collision with paddle
        if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x < paddle_pos + 3) {
            ball_dy = -ball_dy;
        }

        // Ball collision with bricks
        if (ball_y < BRICK_ROWS) {
            if (bricks[ball_y][ball_x / 3]) {
                bricks[ball_y][ball_x / 3] = 0; // Brick destroyed
                ball_dy = -ball_dy;
                score += 10;
            }
        }

        // Check for game over
        if (ball_y >= HEIGHT) {
            printf("Game Over! Final Score: %d\n", score);
            break;
        }

        usleep(50000); // Control the speed of the game
    }
}

int main() {
    printf("Welcome to the Cheerful Breakout Game!\n");
    printf("Use 'a' to move left, 'd' to move right, and 'q' to quit.\n");
    
    initialize_game();
    game_loop();
    
    return 0;
}