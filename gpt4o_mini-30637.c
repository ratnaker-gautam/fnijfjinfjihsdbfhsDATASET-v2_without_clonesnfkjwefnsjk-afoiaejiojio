//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define NUM_BRICKS 24

char screen[HEIGHT][WIDTH];
int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_x = WIDTH / 2, ball_y = HEIGHT - 2;
int ball_dx = 1, ball_dy = -1;
int bricks[NUM_BRICKS][2];

struct termios original_tio;

void setup_terminal() {
    tcgetattr(STDIN_FILENO, &original_tio);
    struct termios new_tio = original_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
}

void restore_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_tio);
}

int kbhit() {
    struct termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    struct termios newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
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

void initialize_bricks() {
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i][0] = (i % (WIDTH / 4)) * 4 + 2; // X position
        bricks[i][1] = (i / (WIDTH / 4)) + 1; // Y position
    }
}

void draw_screen() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == paddle_pos && i == HEIGHT - 1) {
                printf("=====");
            } else if (j == ball_x && i == ball_y) {
                printf("O");
            } else {
                int brick_found = 0;
                for (int k = 0; k < NUM_BRICKS; k++) {
                    if (bricks[k][0] == j && bricks[k][1] == i) {
                        printf("#");
                        brick_found = 1;
                        break;
                    }
                }
                if (!brick_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) ball_dx *= -1;
    if (ball_y <= 0) ball_dy *= -1;

    // Ball collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy *= -1;
    }

    // Ball collision with bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i][0] == ball_x && bricks[i][1] == ball_y) {
            ball_dy *= -1;
            bricks[i][0] = -1; // Remove brick
            bricks[i][1] = -1;
        }
    }
}

void move_paddle(int direction) {
    paddle_pos += direction;
    if (paddle_pos < 0) paddle_pos = 0;
    if (paddle_pos > WIDTH - PADDLE_WIDTH) paddle_pos = WIDTH - PADDLE_WIDTH;
}

int main() {
    setup_terminal();

    initialize_bricks();

    while (1) {
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') move_paddle(-1);
            if (ch == 'd') move_paddle(1);
            if (ch == 'q') break; // Quit the game
        }

        update_ball();
        draw_screen();
        usleep(100000); // Control the speed of the game
    }

    restore_terminal();
    return 0;
}