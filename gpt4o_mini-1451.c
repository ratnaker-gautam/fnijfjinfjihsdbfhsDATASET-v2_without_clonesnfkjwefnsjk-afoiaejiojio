//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define MAX_ENEMIES 5
#define MAX_BULLETS 10
#define ENEMY_CHAR 'E'
#define PLAYER_CHAR 'P'
#define BULLET_CHAR '|'
#define SCREEN_HEIGHT 20
#define SCREEN_WIDTH 40

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
    int active;
} Bullet;

typedef struct {
    int x, y;
} Player;

void initialize_game(Player *player, Enemy enemies[], Bullet bullets[]);
void draw_game(Player player, Enemy enemies[], Bullet bullets[]);
void move_enemies(Enemy enemies[]);
void shoot_bullet(Player player, Bullet bullets[], int *bullet_index);
void update_bullets(Bullet bullets[], Enemy enemies[]);
void display_message(const char *message);

int main() {
    Player player;
    Enemy enemies[MAX_ENEMIES];
    Bullet bullets[MAX_BULLETS] = {0};
    int bullet_index = 0;
    char ch;

    initscr();
    curs_set(0);
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(100); // set input timeout

    initialize_game(&player, enemies, bullets);

    while (1) {
        clear();
        draw_game(player, enemies, bullets);

        ch = getch();
        if (ch == 'q') break; // Quit the game
        if (ch == KEY_LEFT && player.x > 0) player.x--;
        if (ch == KEY_RIGHT && player.x < SCREEN_WIDTH - 1) player.x++;
        if (ch == ' ') shoot_bullet(player, bullets, &bullet_index);

        move_enemies(enemies);
        update_bullets(bullets, enemies);

        refresh();
        usleep(100000); // Sleep for a short duration
    }

    endwin();
    return 0;
}

void initialize_game(Player *player, Enemy enemies[], Bullet bullets[]) {
    player->x = SCREEN_WIDTH / 2;
    player->y = SCREEN_HEIGHT - 1;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = (i + 1) * (SCREEN_WIDTH / (MAX_ENEMIES + 1));
        enemies[i].y = 0;
        enemies[i].alive = 1;
    }
}

void draw_game(Player player, Enemy enemies[], Bullet bullets[]) {
    mvaddch(player.y, player.x, PLAYER_CHAR);
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            mvaddch(enemies[i].y, enemies[i].x, ENEMY_CHAR);
        }
    }
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            mvaddch(bullets[i].y, bullets[i].x, BULLET_CHAR);
        }
    }
}

void move_enemies(Enemy enemies[]) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= SCREEN_HEIGHT) {
                enemies[i].alive = 0; // Mark as not alive if it reaches the bottom
            }
        }
    }
}

void shoot_bullet(Player player, Bullet bullets[], int *bullet_index) {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) {
            bullets[i].x = player.x;
            bullets[i].y = player.y - 1;
            bullets[i].active = 1;
            *bullet_index = i; 
            break;
        }
    }
}

void update_bullets(Bullet bullets[], Enemy enemies[]) {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0; // Deactivate bullet if it goes off-screen
            } else {
                // Check for collision with enemies
                for (int j = 0; j < MAX_ENEMIES; j++) {
                    if (enemies[j].alive && bullets[i].x == enemies[j].x && bullets[i].y == enemies[j].y) {
                        enemies[j].alive = 0; // Mark enemy as not alive if hit
                        bullets[i].active = 0; // Deactivate the bullet
                    }
                }
            }
        }
    }
}

void display_message(const char *message) {
    mvprintw(SCREEN_HEIGHT / 2, (SCREEN_WIDTH - strlen(message)) / 2, "%s", message);
    refresh();
}