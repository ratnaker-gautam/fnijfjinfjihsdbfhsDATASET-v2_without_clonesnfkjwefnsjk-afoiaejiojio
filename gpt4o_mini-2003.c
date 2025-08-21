//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_WIDTH 5

char screen[HEIGHT][WIDTH];
int paddle_pos = WIDTH / 2;
int ball_x = WIDTH / 2, ball_y = HEIGHT - 2;
int ball_dir_x = 1, ball_dir_y = -1;
int score = 0;

void clear_screen() {
    printf("\033[H\033[J");
}

void setup_screen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1) {
                if (x >= paddle_pos && x < paddle_pos + PADDLE_WIDTH) 
                    screen[y][x] = '=';
                else 
                    screen[y][x] = ' ';
            } else if (y < HEIGHT - 2) {
                screen[y][x] = ' ';
            }
        }
    }
}

void draw_screen() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", screen[y][x]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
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
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1; 
    }
    return 0;
}

void update_ball_position() {
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x = -ball_dir_x; 
    }
    if (ball_y <= 0) {
        ball_dir_y = -ball_dir_y; 
    } else if (ball_y == HEIGHT - 1) { 
        if (ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
            score += 10;
            ball_dir_y = -ball_dir_y; 
        } else {
            printf("Game Over! Final Score: %d\n", score);
            exit(0);
        }
    }
}

void move_paddle(int direction) {
    paddle_pos += direction;
    if (paddle_pos < 0) paddle_pos = 0;
    if (paddle_pos > WIDTH - PADDLE_WIDTH) paddle_pos = WIDTH - PADDLE_WIDTH;
}

int main() {
    setup_screen();
    while (1) {
        screen[ball_y][ball_x] = 'o'; 
        draw_screen();
        screen[ball_y][ball_x] = ' '; 

        if (kbhit()) {
            char key = getchar();
            if (key == 'a') move_paddle(-1);
            if (key == 'd') move_paddle(1);
            if (key == 'q') {
                printf("Quit game. Final Score: %d\n", score);
                break;
            }
        }

        update_ball_position();
        screen[ball_y][ball_x] = 'o'; 

        usleep(100000);
    }
    return 0;
}