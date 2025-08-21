//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ENEMIES 10
#define WIDTH 30
#define HEIGHT 15

typedef struct {
    int x, y;
    bool alive;
} Enemy;

typedef struct {
    int x, y;
    bool alive;
} Player;

void initialize(Player *player, Enemy enemies[], int enemy_count) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    player->alive = true;

    for (int i = 0; i < enemy_count; i++) {
        enemies[i].x = i * (WIDTH / enemy_count);
        enemies[i].y = 0;
        enemies[i].alive = true;
    }
}

void draw(Player *player, Enemy enemies[], int enemy_count) {
    clear();
    mvprintw(player->y, player->x, "A");

    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].alive) {
            mvprintw(enemies[i].y, enemies[i].x, "M");
        }
    }

    refresh();
}

void update(Enemy enemies[], int enemy_count) {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= HEIGHT) {
                enemies[i].alive = false; // Remove enemy if it reaches the bottom
            }
        }
    }
}

bool check_collision(Player *player, Enemy enemies[], int enemy_count) {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].alive && player->y == enemies[i].y && player->x == enemies[i].x) {
            return true; // Collision detected
        }
    }
    return false;
}

int main() {
    Player player;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count = MAX_ENEMIES;

    initscr();
    noecho();
    cbreak();
    curs_set(0);
    timeout(100); // Refreshes every 100ms

    initialize(&player, enemies, enemy_count);

    while (player.alive) {
        draw(&player, enemies, enemy_count);
        update(enemies, enemy_count);

        int ch = getch();
        switch (ch) {
            case KEY_LEFT:
                if (player.x > 0) player.x--;
                break;
            case KEY_RIGHT:
                if (player.x < WIDTH - 1) player.x++;
                break;
            case 'q':
                player.alive = false; // Quit the game when 'q' is pressed
                break;
        }

        if (check_collision(&player, enemies, enemy_count)) {
            player.alive = false; // Player collision with enemies
        }
    }

    endwin();
    printf("Game Over!\n");
    return 0;
}