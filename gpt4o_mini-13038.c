//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_INVADERS 5

typedef struct {
    int x, y;
    int alive;
} Player;

typedef struct {
    int x, y;
    int alive;
} Invader;

typedef struct {
    int x, y;
    int alive;
} Bullet;

void initialize(Player *player, Invader invaders[], Bullet bullets[], int *bullet_count) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    player->alive = 1;

    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].x = i * 7 + 1;
        invaders[i].y = 1;
        invaders[i].alive = 1;
    }

    *bullet_count = 0;
}

void draw(Player player, Invader invaders[], Bullet bullets[], int bullet_count) {
    clear();
    mvprintw(player.y, player.x, "A");

    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].alive) {
            mvprintw(invaders[i].y, invaders[i].x, "V");
        }
    }

    for (int i = 0; i < bullet_count; i++) {
        if (bullets[i].alive) {
            mvprintw(bullets[i].y, bullets[i].x, "|");
        }
    }

    refresh();
}

void move_player(Player *player, int direction) {
    player->x += direction;
    if (player->x < 1) player->x = 1;
    if (player->x > WIDTH - 1) player->x = WIDTH - 1;
}

void shoot(Bullet bullets[], int *bullet_count, Player player) {
    if (*bullet_count < 10) {
        bullets[*bullet_count].x = player.x;
        bullets[*bullet_count].y = player.y - 1;
        bullets[*bullet_count].alive = 1;
        (*bullet_count)++;
    }
}

void move_bullets(Bullet bullets[], int *bullet_count) {
    for (int i = 0; i < *bullet_count; i++) {
        if (bullets[i].alive) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].alive = 0;
            }
        }
    }
}

void move_invaders(Invader invaders[]) {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].alive) {
            invaders[i].y++;
        }
    }
}

void check_collisions(Bullet bullets[], int *bullet_count, Invader invaders[]) {
    for (int i = 0; i < *bullet_count; i++) {
        for (int j = 0; j < NUM_INVADERS; j++) {
            if (bullets[i].alive && invaders[j].alive) {
                if (bullets[i].x == invaders[j].x && bullets[i].y == invaders[j].y) {
                    bullets[i].alive = 0;
                    invaders[j].alive = 0;
                }
            }
        }
    }
}

int main() {
    Player player;
    Invader invaders[NUM_INVADERS];
    Bullet bullets[10];
    int bullet_count;

    initscr();            // Initialize ncurses
    cbreak();             // Disable line buffering
    noecho();             // Don't display input
    keypad(stdscr, TRUE); // Enable arrow keys
    timeout(100);         // Set input timeout

    initialize(&player, invaders, bullets, &bullet_count);

    while (player.alive) {
        draw(player, invaders, bullets, bullet_count);
        
        int ch = getch();
        if (ch == KEY_LEFT) move_player(&player, -1);
        if (ch == KEY_RIGHT) move_player(&player, 1);
        if (ch == ' ') shoot(bullets, &bullet_count, player);

        move_bullets(bullets, &bullet_count);
        move_invaders(invaders);
        check_collisions(bullets, &bullet_count, invaders);

        usleep(100000); // Sleep to control game speed
    }

    endwin(); // End ncurses mode
    return 0;
}