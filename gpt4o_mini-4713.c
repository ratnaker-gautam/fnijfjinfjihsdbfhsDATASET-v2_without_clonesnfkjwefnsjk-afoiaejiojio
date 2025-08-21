//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 8
#define BALL_CHAR 'O'
#define PADDLE_CHAR '='
#define BRICK_CHAR '#'
#define EMPTY_CHAR ' '

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y, ball_dx, ball_dy;
int bricks[HEIGHT][WIDTH];

void initialize_game() {
    paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = 1; // Direction of ball movement in X
    ball_dy = 1; // Direction of ball movement in Y

    // Create bricks
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            bricks[i][j] = (i < 2 && j % 4 != 0) ? 1 : 0; // Simple brick layout
        }
    }
}

void draw_screen() {
    // Clear screen
    printf("\033[H\033[J");

    // Draw bricks
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bricks[i][j]) {
                screen[i][j] = BRICK_CHAR;
            } else {
                screen[i][j] = EMPTY_CHAR;
            }
        }
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle_pos + i < WIDTH) {
            screen[HEIGHT - 1][paddle_pos + i] = PADDLE_CHAR;
        }
    }

    // Draw ball
    if (ball_y >= 0 && ball_y < HEIGHT && ball_x >= 0 && ball_x < WIDTH) {
        screen[ball_y][ball_x] = BALL_CHAR;
    }

    // Render the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%.*s\n", WIDTH, screen[i]);
    }
}

void update_ball() {
    // Clear current ball position
    if (ball_y >= 0 && ball_y < HEIGHT && ball_x >= 0 && ball_x < WIDTH) {
        screen[ball_y][ball_x] = EMPTY_CHAR;
    }

    // Update ball position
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
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy = -ball_dy;
    }

    // Collision with bricks
    if (ball_y >= 0 && ball_y < HEIGHT) {
        if (bricks[ball_y][ball_x]) {
            bricks[ball_y][ball_x] = 0; // Destroy brick
            ball_dy = -ball_dy;
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    
    return (c != EOF) ? c : -1;
}

void move_paddle(char direction) {
    if (direction == 'l' && paddle_pos > 0) {
        paddle_pos--;
    } else if (direction == 'r' && paddle_pos < WIDTH - PADDLE_WIDTH) {
        paddle_pos++;
    }
}

int main() {
    initialize_game();

    while (1) {
        draw_screen();
        
        update_ball();
        
        int ch = kbhit();
        if (ch != -1) {
            if (ch == 'q') break;
            if (ch == 'a') move_paddle('l');
            if (ch == 'd') move_paddle('r');
        }

        usleep(100000); // Sleep for a while
    }

    printf("The game has ended! Until next time, Watson!\n");
    return 0;
}