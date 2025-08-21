//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_COUNT 5
#define BULLET '*' 
#define ALIEN 'X' 
#define PLAYER '^'

char screen[HEIGHT][WIDTH+1];
int player_pos = WIDTH / 2;
int aliens[ALIEN_COUNT][2]; // x, y coordinates of aliens
int bullet_x = -1; // Bullet off-screen initially
int bullet_y = -1; // Bullet off-screen initially

void setup_aliens() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i][0] = (i * 6) + 1; // x position
        aliens[i][1] = 1; // y position
    }
}

void clear_screen() {
    printf("\033[2J\033[H");
}

void draw_screen() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
        screen[y][WIDTH] = '\0'; // Null-terminate for printf
    }

    // Draw player
    screen[HEIGHT - 1][player_pos] = PLAYER;

    // Draw aliens
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i][1] < HEIGHT) {
            screen[aliens[i][1]][aliens[i][0]] = ALIEN;
        }
    }

    // Draw bullet
    if (bullet_y >= 0 && bullet_y < HEIGHT) {
        screen[bullet_y][bullet_x] = BULLET;
    }

    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", screen[y]);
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
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_bullet() {
    if (bullet_y >= 0) {
        bullet_y -= 1; // Move bullet up
        // Check for collisions with aliens
        for (int i = 0; i < ALIEN_COUNT; i++) {
            if (bullet_x == aliens[i][0] && bullet_y == aliens[i][1]) {
                aliens[i][1] = HEIGHT; // Remove alien by moving off-screen
                bullet_y = -1; // Reset bullet
                return;
            }
        }
        // Reset bullet if it goes off-screen
        if (bullet_y < 0) {
            bullet_y = -1;
        }
    }
}

void update_aliens() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i][1] < HEIGHT) {
            aliens[i][1] += 1; // Move aliens down
        }
    }
}

int main() {
    srand(time(NULL));
    setup_aliens();

    while (1) {
        draw_screen();

        // Control player
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && player_pos > 0) {
                player_pos--;
            }
            if (ch == 'd' && player_pos < WIDTH - 1) {
                player_pos++;
            }
            if (ch == ' ') {
                if (bullet_y < 0) { // Fire bullet if not already fired
                    bullet_x = player_pos;
                    bullet_y = HEIGHT - 2;
                }
            }
        }
        update_bullet();
        update_aliens();
        usleep(200000); // Sleep for 200ms
    }

    return 0;
}