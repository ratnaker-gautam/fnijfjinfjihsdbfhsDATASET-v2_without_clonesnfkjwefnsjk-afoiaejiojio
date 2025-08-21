//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define SCREEN_WIDTH 30
#define SCREEN_HEIGHT 20
#define ALIEN_COUNT 5
#define BULLET_COUNT 1

char screen[SCREEN_HEIGHT][SCREEN_WIDTH];
int ship_x = SCREEN_WIDTH / 2;
int aliens[ALIEN_COUNT][2];
int bullets[BULLET_COUNT][2];
int bullet_active = 0;

struct termios original_tio;

void init_terminal() {
    struct termios new_tio;
    tcgetattr(STDIN_FILENO, &original_tio);
    new_tio = original_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
}

void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_tio);
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw() {
    clear_screen();
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }

    // Draw ship
    screen[SCREEN_HEIGHT - 1][ship_x] = '^';

    // Draw aliens
    for (int i = 0; i < ALIEN_COUNT; i++) {
        screen[aliens[i][1]][aliens[i][0]] = 'A';
    }

    // Draw bullet
    if (bullet_active) {
        screen[bullets[0][1]][bullets[0][0]] = '|';
    }

    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        printf("%s\n", screen[y]);
    }
}

void spawn_aliens() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i][0] = i * 5; // Spread them out
        aliens[i][1] = 1;     // All on the second row
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_bullet() {
    if (bullet_active) {
        bullets[0][1] -= 1; // Move bullet up
        if (bullets[0][1] < 0) {
            bullet_active = 0; // Bullet went off screen
        }
    }
}

void check_collision() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (bullets[0][0] == aliens[i][0] && bullets[0][1] == aliens[i][1]) {
            bullet_active = 0; // Collision occurred
            aliens[i][0] = -1; // Remove alien by moving it off screen
        }
    }
}

int main() {
    init_terminal();
    spawn_aliens();
    bullets[0][0] = ship_x; // Start bullet where the ship is
    bullets[0][1] = SCREEN_HEIGHT - 2; // Just above the ship

    while (1) {
        draw();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && ship_x > 0) {
                ship_x--; // Move left
            } else if (ch == 'd' && ship_x < SCREEN_WIDTH - 1) {
                ship_x++; // Move right
            } else if (ch == ' ' && !bullet_active) {
                bullet_active = 1;
                bullets[0][0] = ship_x;
                bullets[0][1] = SCREEN_HEIGHT - 2; // Bullet fired
            }
        }

        move_bullet();
        check_collision();
        usleep(100000); // Delay to control game speed
    }

    reset_terminal();
    return 0;
}