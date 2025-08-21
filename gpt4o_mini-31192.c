//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <stdbool.h>
#include <signal.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    bool alive;
} Player;

typedef struct {
    int x, y;
    bool alive;
} Enemy;

typedef struct {
    int x, y;
    bool alive;
} Bullet;

Player player;
Enemy enemies[MAX_ENEMIES];
Bullet bullet;

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.alive = true;
    
    bullet.alive = false;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = (i % 5) * 8 + 5;
        enemies[i].y = (i / 5);
        enemies[i].alive = true;
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("^");
            } else if (bullet.alive && i == bullet.y && j == bullet.x) {
                printf("|");
            } else {
                bool enemy_drawn = false;
                for (int k = 0; k < MAX_ENEMIES; k++) {
                    if (enemies[k].alive && enemies[k].y == i && enemies[k].x == j) {
                        printf("X");
                        enemy_drawn = true;
                    }
                }
                if (!enemy_drawn) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void move_player(int direction) {
    player.x += direction;
    if (player.x < 0) player.x = 0;
    if (player.x >= WIDTH) player.x = WIDTH - 1;
}

void shoot() {
    if (!bullet.alive) {
        bullet.x = player.x;
        bullet.y = player.y - 1;
        bullet.alive = true;
    }
}

void update_bullet() {
    if (bullet.alive) {
        bullet.y--;
        if (bullet.y < 0) {
            bullet.alive = false;
        }
    }
}

void update_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            if (rand() % 10 < 2) {
                enemies[i].y++;
                if (enemies[i].y >= HEIGHT) {
                    player.alive = false; // Game over!
                }
            }
        }
    }
}

void check_collisions() {
    if (bullet.alive) {
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].alive && enemies[i].x == bullet.x && enemies[i].y == bullet.y) {
                enemies[i].alive = false;
                bullet.alive = false;
                break;
            }
        }
    }
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void signal_handler(int sig) {
    player.alive = false; // Allows graceful exit on Ctrl+C
}

int main() {
    srand(time(NULL));
    signal(SIGINT, signal_handler);

    setup();
    
    while (player.alive) {
        draw();
        int input = getch();

        switch (input) {
            case 'a':
                move_player(-1);
                break;
            case 'd':
                move_player(1);
                break;
            case ' ':
                shoot();
                break;
        }

        update_bullet();
        update_enemies();
        check_collisions();
        usleep(100000); // Sleep for 100 ms
    }
    
    printf("Game Over!\n");
    return 0;
}