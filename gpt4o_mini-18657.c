//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    int active;
} Bullet;

typedef struct {
    int x, y;
    int active;
} Enemy;

void init_game() {
    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    srand(time(NULL));
}

void draw_border() {
    for (int x = 0; x < WIDTH; x++) {
        mvaddch(0, x, '#');
        mvaddch(HEIGHT - 1, x, '#');
    }
    for (int y = 0; y < HEIGHT; y++) {
        mvaddch(y, 0, '#');
        mvaddch(y, WIDTH - 1, '#');
    }
}

void draw_player(int player_x) {
    mvaddch(HEIGHT - 2, player_x, '^');
}

void draw_bullet(Bullet *bullet) {
    if (bullet->active) {
        mvaddch(bullet->y, bullet->x, '|');
    }
}

void draw_enemy(Enemy *enemy) {
    if (enemy->active) {
        mvaddch(enemy->y, enemy->x, 'W');
    }
}

void update_bullet(Bullet *bullet) {
    if (bullet->active) {
        bullet->y--;
        if (bullet->y < 1) {
            bullet->active = 0;
        }
    }
}

void update_enemy(Enemy *enemy) {
    if (enemy->active) {
        enemy->y++;
        if (enemy->y >= HEIGHT - 1) {
            enemy->active = 0;
        }
    }
}

void check_collision(Bullet *bullet, Enemy *enemy) {
    if (bullet->active && enemy->active) {
        if (bullet->x == enemy->x && bullet->y == enemy->y) {
            bullet->active = 0;
            enemy->active = 0;
        }
    }
}

int main() {
    init_game();

    int player_x = WIDTH / 2;
    Bullet bullet = {player_x, HEIGHT - 3, 0};
    Enemy enemies[MAX_ENEMIES];
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % (WIDTH - 2) + 1;
        enemies[i].y = rand() % 10 + 1;
        enemies[i].active = 1;
    }

    draw_border();
    int ch;
    while (1) {
        clear();
        draw_border();
        draw_player(player_x);

        for (int i = 0; i < MAX_ENEMIES; i++) {
            draw_enemy(&enemies[i]);
            update_enemy(&enemies[i]);
        }

        draw_bullet(&bullet);
        update_bullet(&bullet);
        
        if (bullet.active) {
            for (int i = 0; i < MAX_ENEMIES; i++) {
                check_collision(&bullet, &enemies[i]);
            }
        }

        refresh();
        ch = getch();
        if (ch == KEY_LEFT && player_x > 1) {
            player_x--;
        } else if (ch == KEY_RIGHT && player_x < WIDTH - 2) {
            player_x++;
        } else if (ch == ' ') {
            if (!bullet.active) {
                bullet.x = player_x;
                bullet.y = HEIGHT - 3;
                bullet.active = 1;
            }
        } else if (ch == 'q') {
            break;
        }

        usleep(100000);  // Control the game speed
    }

    endwin(); // End ncurses mode
    return 0;
}