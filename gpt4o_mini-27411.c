//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH  40
#define HEIGHT 20
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
    int alive;
} Player;

void init_game(Player *player, Enemy enemies[]) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    player->alive = 1;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * (WIDTH / NUM_ENEMIES);
        enemies[i].y = 0;
        enemies[i].alive = 1;
    }
}

void draw(Player player, Enemy enemies[]) {
    clear();
    if (player.alive) {
        mvaddch(player.y, player.x, 'A');
    }
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive) {
            mvaddch(enemies[i].y, enemies[i].x, 'E');
        }
    }
    refresh();
}

void move_player(Player *player, int direction) {
    player->x += direction;
    if (player->x < 0) player->x = 0;
    if (player->x >= WIDTH) player->x = WIDTH - 1;
}

void move_enemies(Enemy enemies[]) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= HEIGHT) {
                enemies[i].alive = 0; // Enemy hits the ground
            }
        }
    }
}

int main() {
    Player player;
    Enemy enemies[NUM_ENEMIES];
    char input;
    
    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    curs_set(0);

    init_game(&player, enemies);

    while (player.alive) {
        draw(player, enemies);
        input = getch();

        switch (input) {
            case 'a': move_player(&player, -1); break;
            case 'd': move_player(&player, 1); break;
            case 'q': player.alive = 0; break; // Quit
        }

        move_enemies(enemies);
        usleep(100000); // Delay to control speed
    }

    endwin();
    printf("Game Over\n");
    return 0;
}