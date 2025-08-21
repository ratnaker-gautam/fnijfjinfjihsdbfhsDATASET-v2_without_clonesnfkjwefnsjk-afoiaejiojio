//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ALIENS 5
#define NUM_BULLETS 5

struct Bullet {
    int x, y;
    int active;
};

struct Alien {
    int x, y;
};

struct Player {
    int x, y;
};

struct Player player;
struct Alien aliens[NUM_ALIENS];
struct Bullet bullets[NUM_BULLETS];

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = i * 5 + 1;
        aliens[i].y = 1;
    }

    for (int i = 0; i < NUM_BULLETS; i++) {
        bullets[i].active = 0;
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw() {
    clear_screen();

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) {
                printf("A"); // Player
            } else if (y == HEIGHT - 1 && x >= 0 && x < NUM_BULLETS && bullets[x].active) {
                printf("|"); // Bullet
            } else {
                int alien_found = 0;
                for (int j = 0; j < NUM_ALIENS; j++) {
                    if (aliens[j].x == x && aliens[j].y == y) {
                        printf("V"); // Alien
                        alien_found = 1;
                        break;
                    }
                }
                if (!alien_found) printf(" ");
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void move_bullets() {
    for (int i = 0; i < NUM_BULLETS; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0;
            } else {
                for (int j = 0; j < NUM_ALIENS; j++) {
                    if (bullets[i].x == aliens[j].x && bullets[i].y == aliens[j].y) {
                        bullets[i].active = 0;
                        aliens[j].y = -1; // Alien destroyed
                    }
                }
            }
        }
    }
}

void shoot() {
    for (int i = 0; i < NUM_BULLETS; i++) {
        if (!bullets[i].active) {
            bullets[i].x = player.x;
            bullets[i].y = player.y - 1;
            bullets[i].active = 1;
            break;
        }
    }
}

void move_player(int dir) {
    player.x += dir;
    if (player.x < 0) player.x = 0;
    if (player.x >= WIDTH) player.x = WIDTH - 1;
}

int main() {
    init_game();

    while (1) {
        draw();

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') move_player(-1);
            else if (ch == 'd') move_player(1);
            else if (ch == ' ') shoot();
        }

        move_bullets();
        usleep(100000); // Control the game speed
    }

    return 0;
}