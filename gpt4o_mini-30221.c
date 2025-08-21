//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int active;
} Bullet;

void initialize_game(Player *player, Enemy enemies[], Bullet *bullet) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    bullet->active = 0;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = i / 2;  // Space them vertically
        enemies[i].alive = 1;
    }
}

void draw_player(Player *player) {
    mvprintw(player->y, player->x, "^");
}

void draw_enemies(Enemy enemies[]) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            mvprintw(enemies[i].y, enemies[i].x, "X");
        }
    }
}

void draw_bullet(Bullet *bullet) {
    if (bullet->active) {
        mvprintw(bullet->y, bullet->x, "|");
    }
}

void update_enemies(Enemy enemies[]) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= HEIGHT) {
                enemies[i].alive = 0;  // Mark enemy as dead when it goes off-screen
            }
        }
    }
}

void update_bullet(Bullet *bullet) {
    if (bullet->active) {
        bullet->y--;
        if (bullet->y < 0) {
            bullet->active = 0; // Deactivate bullet when it goes off-screen
        }
    }
}

void check_collisions(Bullet *bullet, Enemy enemies[]) {
    if (bullet->active) {
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].alive && bullet->x == enemies[i].x && bullet->y == enemies[i].y) {
                enemies[i].alive = 0; // Mark enemy as dead on hit
                bullet->active = 0; // Deactivate bullet
            }
        }
    }
}

int main() {
    Player player;
    Enemy enemies[MAX_ENEMIES];
    Bullet bullet;

    srand(time(0));
    initscr();            // Start ncurses mode
    noecho();            // Don't echo keystrokes
    cbreak();            // Disable line buffering
    curs_set(0);         // Hide cursor

    initialize_game(&player, enemies, &bullet);

    while (1) {
        clear();          // Clear the screen

        draw_player(&player);
        draw_enemies(enemies);
        draw_bullet(&bullet);

        refresh();        // Refresh the screen to show changes
        usleep(50000);    // Sleep for a bit

        // Get user input
        int ch = getch();
        switch (ch) {
            case 'a':
                if (player.x > 0) player.x--;
                break;
            case 'd':
                if (player.x < WIDTH - 1) player.x++;
                break;
            case ' ':
                if (!bullet.active) {
                    bullet.x = player.x;
                    bullet.y = player.y - 1;
                    bullet.active = 1;
                }
                break;
            case 'q':
                endwin(); // Exit ncurses mode
                exit(0);
        }

        update_enemies(enemies);
        update_bullet(&bullet);
        check_collisions(&bullet, enemies);
    }

    endwin(); // End ncurses
    return 0;
}