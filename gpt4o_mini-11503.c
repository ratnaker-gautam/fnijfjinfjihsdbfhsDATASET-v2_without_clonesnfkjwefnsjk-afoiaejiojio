//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROW 3
#define BRICK_COL 10
#define PADDLE_WIDTH 7

char screen[HEIGHT][WIDTH];
int bricks[BRICK_ROW][BRICK_COL];
int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;

struct termios orig_term_attr;

void setup_terminal() {
    struct termios new_term_attr;
    tcgetattr(0, &orig_term_attr);
    new_term_attr = orig_term_attr;
    new_term_attr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &new_term_attr);
}

void reset_terminal() {
    tcsetattr(0, TCSANOW, &orig_term_attr);
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (screen[y][x] != '\0') {
                putchar(screen[y][x]);
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
}

void init_game() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = '\0';
        }
    }

    for (int y = 0; y < BRICK_ROW; y++) {
        for (int x = 0; x < BRICK_COL; x++) {
            if (y % 2 == 0) {
                bricks[y][x] = 1;
                screen[y + 1][x * 4 + 5] = '#';
                screen[y + 1][x * 4 + 6] = '#';
                screen[y + 1][x * 4 + 7] = '#';
            } else {
                bricks[y][x] = 0;
            }
        }
    }
}

int kbhit() {
    int ch = fgetc(stdin);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    } 
    return 0;
}

void update_ball() {
    if (ball_x >= WIDTH - 1 || ball_x <= 0) ball_dx *= -1;
    if (ball_y <= 0) ball_dy *= -1;
    if (ball_y >= HEIGHT - 1) {
        ball_y = HEIGHT - 2; // Reset ball position
        ball_x = WIDTH / 2;
    }
    
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_pos && ball_x <= paddle_pos + PADDLE_WIDTH) {
        ball_dy *= -1;
    }

    if (bricks[(ball_y / 2)][(ball_x - 5) / 4] == 1) {
        bricks[(ball_y / 2)][(ball_x - 5) / 4] = 0;
        ball_dy *= -1;
    }

    ball_x += ball_dx;
    ball_y += ball_dy;
}

void draw_paddle() {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        screen[HEIGHT - 1][paddle_pos + i] = '-';
    }
}

void clear_paddle() {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        screen[HEIGHT - 1][paddle_pos + i] = '\0';
    }
}

void move_paddle(int direction) {
    clear_paddle();
    paddle_pos += direction;
    if (paddle_pos < 0) paddle_pos = 0;
    if (paddle_pos > WIDTH - PADDLE_WIDTH) paddle_pos = WIDTH - PADDLE_WIDTH;
    draw_paddle();
}

int main() {
    setup_terminal();
    init_game();
    draw_paddle();
    
    while (1) {
        update_ball();
        draw();

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') move_paddle(-1);
            if (ch == 'd') move_paddle(1);
            if (ch == 'q') break; // Quit the game
        }
        
        usleep(100000); // 10 FPS
    }

    reset_terminal();
    printf("Game Over!\n");
    return 0;
}