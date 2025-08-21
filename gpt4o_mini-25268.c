//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: sophisticated
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5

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

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * 7 + 2;
        enemies[i].y = 1;
        enemies[i].alive = 1;
    }

    bullet->active = 0;
}

void draw(Player player, Enemy enemies[], Bullet bullet) {
    clear();
    mvprintw(player.y, player.x, "A");

    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive) {
            mvprintw(enemies[i].y, enemies[i].x, "M");
        }
    }

    if (bullet.active) {
        mvprintw(bullet.y, bullet.x, "|");
    }

    refresh();
}

void update_bullet(Bullet *bullet) {
    if (bullet->active) {
        bullet->y--;
        if (bullet->y < 0) {
            bullet->active = 0;
        }
    }
}

void check_collision(Enemy enemies[], Bullet *bullet) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive && 
            enemies[i].x == bullet->x && 
            enemies[i].y == bullet->y) {
            enemies[i].alive = 0;
            bullet->active = 0;
        }
    }
}

int main() {
    Player player;
    Enemy enemies[NUM_ENEMIES];
    Bullet bullet;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);
    srand(time(NULL));

    initialize_game(&player, enemies, &bullet);

    while (1) {
        draw(player, enemies, bullet);

        int ch = getch();
        switch (ch) {
            case KEY_LEFT:
                if (player.x > 0) player.x--;
                break;
            case KEY_RIGHT:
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
                endwin();
                exit(0);
        }

        update_bullet(&bullet);
        check_collision(enemies, &bullet);
        usleep(20000); // Control the game speed
    }

    endwin();
    return 0;
}