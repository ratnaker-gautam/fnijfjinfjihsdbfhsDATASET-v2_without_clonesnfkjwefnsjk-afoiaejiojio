//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: minimalist
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 30
#define HEIGHT 20
#define INVADERS_ROW 5
#define INVADERS_COL 10
#define BULLET_WIDTH 1

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    char active;
} Bullet;

typedef struct {
    int x, y;
    char active;
} Invader;

Player player;
Bullet bullet;
Invader invaders[INVADERS_ROW][INVADERS_COL];

void init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    timeout(100);
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    bullet.active = 0;
    for (int i = 0; i < INVADERS_ROW; i++)
        for (int j = 0; j < INVADERS_COL; j++) {
            invaders[i][j].x = j * 2 + 1;
            invaders[i][j].y = i + 1;
            invaders[i][j].active = 1;
        }
}

void draw() {
    clear();
    mvprintw(player.y, player.x, "A");
    if (bullet.active)
        mvprintw(bullet.y, bullet.x, "|");
    for (int i = 0; i < INVADERS_ROW; i++)
        for (int j = 0; j < INVADERS_COL; j++)
            if (invaders[i][j].active)
                mvprintw(invaders[i][j].y, invaders[i][j].x, "V");
    refresh();
}

void move_player(int dir) {
    if (dir > 0 && player.x < WIDTH - 1) player.x++;
    if (dir < 0 && player.x > 0) player.x--;
}

void shoot() {
    if (!bullet.active) {
        bullet.x = player.x;
        bullet.y = player.y - 1;
        bullet.active = 1;
    }
}

void update_bullet() {
    if (bullet.active) {
        if (bullet.y > 0) {
            bullet.y--;
        } else {
            bullet.active = 0;
        }
    }
}

void update_invaders() {
    for (int i = 0; i < INVADERS_ROW; i++)
        for (int j = 0; j < INVADERS_COL; j++)
            if (invaders[i][j].active && bullet.active && bullet.x == invaders[i][j].x && bullet.y == invaders[i][j].y) {
                invaders[i][j].active = 0;
                bullet.active = 0;
            }
}

int main() {
    init();
    int ch;
    while (1) {
        draw();
        ch = getch();
        if (ch == 'q') break;
        if (ch == KEY_LEFT) move_player(-1);
        if (ch == KEY_RIGHT) move_player(1);
        if (ch == ' ') shoot();
        update_bullet();
        update_invaders();
    }
    endwin();
    return 0;
}