//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 15
#define BRICK_COUNT 5

char screen[HEIGHT][WIDTH];
int paddle_pos = WIDTH / 2 - 1;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = -1;  // Ball direction
bool bricks[BRICK_COUNT] = {true, true, true, true, true};

void init_game();
void render();
void update();
void input();
bool collision();
void reset_ball();
void game_loop();

int kbhit(void) {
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

void init_game() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    memset(screen, ' ', sizeof(screen));
    for (int i = 0; i < BRICK_COUNT; i++)
        screen[i + 1][i * 4 + 2] = '#';  // Place bricks on the screen
}

void render() {
    printf("\033[H\033[J");  // Clear screen
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == HEIGHT - 1 && j >= paddle_pos && j < paddle_pos + 3) {
                putchar('=');
            }
            else if (i == ball_y && j == ball_x) {
                putchar('O');
            }
            else if (screen[i][j] != ' ') {
                putchar(screen[i][j]);
            }
            else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
}

void update() {
    if (collision()) {
        ball_dy = -ball_dy;  // Bounce off from the brick
    } else {
        if (ball_x <= 0 || ball_x >= WIDTH - 1) ball_dx = -ball_dx; // Bounce from walls
        if (ball_y <= 0) ball_dy = -ball_dy; // Bounce from top
        if (ball_y >= HEIGHT - 1) {
            printf("Game Over! You lost!\n");
            exit(0);
        }
        ball_x += ball_dx;
        ball_y += ball_dy;
    }
}

void input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle_pos > 0) paddle_pos--;
        if (c == 'd' && paddle_pos < WIDTH - 3) paddle_pos++;
    }
}

bool collision() {
    if (ball_y >= 1 && ball_y < HEIGHT && ball_dx == 1) {
        for (int i = 0; i < BRICK_COUNT; i++) {
            if (screen[1][i * 4 + 2] == '#' && ball_x == i * 4 + 2) {
                screen[1][i * 4 + 2] = ' ';  // Remove brick
                return true;
            }
        }
    }
    return false;
}

void reset_ball() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
}

void game_loop() {
    input();
    update();
    render();
    usleep(100000);  // Control game speed
    game_loop();  // Recursive call to continue the game
}

int main() {
    init_game();
    game_loop();
    return 0;
}