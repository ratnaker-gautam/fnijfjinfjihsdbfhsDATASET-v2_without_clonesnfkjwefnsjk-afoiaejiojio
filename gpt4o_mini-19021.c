//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 10
#define MAX_ENEMIES 10
#define MAX_BULLETS 5

struct Player {
    int x;
};

struct Enemy {
    int x;
    int y;
    int alive;
};

struct Bullet {
    int x;
    int y;
    int active;
};

struct Player player;
struct Enemy enemies[MAX_ENEMIES];
struct Bullet bullets[MAX_BULLETS];

void init_game() {
    player.x = WIDTH / 2;
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = i;
        enemies[i].alive = 1;
    }
    for (int i = 0; i < MAX_BULLETS; i++) {
        bullets[i].active = 0;
    }
}

void draw() {
    system("clear");
    // Draw player
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player.x) {
                printf("A"); // Player ship
            } else {
                int is_enemy = 0;
                for (int k = 0; k < MAX_ENEMIES; k++) {
                    if (enemies[k].alive && enemies[k].x == j && enemies[k].y == i) {
                        printf("V"); // Enemy ship
                        is_enemy = 1;
                    }
                }
                if (!is_enemy) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void move_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= HEIGHT) {
                enemies[i].alive = 0; // Alien reached bottom, get rid of it
            }
        }
    }
}

void move_bullets() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0; // Bullet is off screen
            } else {
                for (int k = 0; k < MAX_ENEMIES; k++) {
                    if (enemies[k].alive && enemies[k].x == bullets[i].x && enemies[k].y == bullets[i].y) {
                        enemies[k].alive = 0;
                        bullets[i].active = 0; // Bullet hit an enemy
                    }
                }
            }
        }
    }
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
    return ch;
}

void shoot() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) {
            bullets[i].x = player.x;
            bullets[i].y = HEIGHT - 2; // Start shooting from player's height
            bullets[i].active = 1;
            break;
        }
    }
}

int main() {
    printf("Welcome to Happy Space Invaders!\n");
    init_game();

    while (1) {
        draw();
        move_enemies();
        move_bullets();

        int ch = kbhit();
        if (ch == 'a' && player.x > 0) player.x--; // Move left
        if (ch == 'd' && player.x < WIDTH - 1) player.x++; // Move right
        if (ch == ' ') shoot(); // Shoot bullet

        usleep(200000); // Sleep to control game speed
    }
    return 0;
}