//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLUMNS 6

char screen[HEIGHT][WIDTH];
int paddle_pos = (WIDTH - PADDLE_WIDTH) / 2;
int ball_x = WIDTH / 2;
int ball_y = HEIGHT - 2;
int ball_dx = 1;
int ball_dy = -1;
int bricks[BRICK_ROWS][BRICK_COLUMNS] = {0};

void clear_screen() {
    printf("\033[H\033[J");
}

void init_bricks() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            bricks[i][j] = 1; // Active brick
        }
    }
}

void draw_screen() {
    clear_screen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + PADDLE_WIDTH)
                printf("=");
            else if (i == ball_y && j == ball_x)
                printf("O");
            else if (bricks[i / 3][j / 5])
                printf("#");
            else
                printf(" ");
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char c;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    if (read(STDIN_FILENO, &c, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return c;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx; // Bounce off walls
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Bounce off the ceiling
    }
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy = -ball_dy; // Bounce off the paddle
    }
    if (ball_y >= HEIGHT) {
        printf("Game Over! You've lost the ball. Better luck next time! 😢\n");
        exit(0);
    }

    // Check for bricks
    if (ball_y < BRICK_ROWS * 3 && ball_x < BRICK_COLUMNS * 5) {
        if (bricks[ball_y / 3][ball_x / 5]) {
            bricks[ball_y / 3][ball_x / 5] = 0; // "Destroy" the brick
            ball_dy = -ball_dy; // Bounce off the brick
        }
    }
}

void move_paddle(int direction) {
    paddle_pos += direction;
    if (paddle_pos < 0) paddle_pos = 0;
    if (paddle_pos > WIDTH - PADDLE_WIDTH) paddle_pos = WIDTH - PADDLE_WIDTH;
}

int main() {
    srand(time(NULL));
    init_bricks();

    while (1) {
        draw_screen();
        update_ball();
        
        int key = kbhit();
        switch (key) {
            case 'a':
                move_paddle(-1);
                break;
            case 'd':
                move_paddle(1);
                break;
            case 'q':
                printf("Thank you for playing! Have a wonderful day! 😊\n");
                return 0;
        }

        usleep(200000); // Control the game's speed
    }

    return 0;
}