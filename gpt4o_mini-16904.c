//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 10
#define NUM_ENEMIES 5
#define BULLET_MAX 1

typedef struct {
    int x, y;
    int active;
} Bullet;

typedef struct {
    int x, y;
} Enemy;

void init();
void draw_player(int x, int y);
void draw_enemy(Enemy enemy);
void draw_bullet(Bullet bullet);
void clear_bullet(Bullet bullet);
void reset_game(Bullet bullets[], Enemy enemies[], int *score);
void update_bullets(Bullet bullets[], Enemy enemies[], int *score);
int check_collision(Bullet bullet, Enemy enemy);
void clean_up();

int main() {
    init();

    int player_x = WIDTH / 2, player_y = HEIGHT - 1;
    Bullet bullets[BULLET_MAX] = { {0, 0, 0} }; 
    Enemy enemies[NUM_ENEMIES];
    int score = 0;
    int ch;

    // Initialize enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = (i * (WIDTH / NUM_ENEMIES)) + 1;
        enemies[i].y = 1;
    }

    while (1) {
        clear();
        draw_player(player_x, player_y);
        for (int i = 0; i < NUM_ENEMIES; i++) {
            draw_enemy(enemies[i]);
        }
        for (int i = 0; i < BULLET_MAX; i++) {
            draw_bullet(bullets[i]);
        }

        mvprintw(0, 0, "Score: %d", score);
        refresh();

        ch = getch();
        if (ch == 'q') {
            break; // Quit game
        } else if (ch == KEY_LEFT && player_x > 1) {
            player_x--;
        } else if (ch == KEY_RIGHT && player_x < WIDTH - 2) {
            for (int i = 0; i < BULLET_MAX; i++) {
                if (!bullets[i].active) {
                    bullets[i].x = player_x;
                    bullets[i].y = player_y - 1;
                    bullets[i].active = 1;
                    break;
                }
            }
        }

        update_bullets(bullets, enemies, &score);
        usleep(100000); // control the game speed
    }

    clean_up();
    return 0;
}

void init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    timeout(100); // Set a timeout for getch
}

void draw_player(int x, int y) {
    mvaddch(y, x, '^');
}

void draw_enemy(Enemy enemy) {
    mvaddch(enemy.y, enemy.x, 'X');
}

void draw_bullet(Bullet bullet) {
    if (bullet.active) {
        mvaddch(bullet.y, bullet.x, '|');
    }
}

void clear_bullet(Bullet bullet) {
    if (bullet.active) {
        mvaddch(bullet.y, bullet.x, ' ');
    }
}

void reset_game(Bullet bullets[], Enemy enemies[], int *score) {
    for (int i = 0; i < BULLET_MAX; i++) {
        bullets[i] = (Bullet){0, 0, 0};
    }
    *score = 0;
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = (i * (WIDTH / NUM_ENEMIES)) + 1;
        enemies[i].y = 1;
    }
}

void update_bullets(Bullet bullets[], Enemy enemies[], int *score) {
    for (int i = 0; i < BULLET_MAX; i++) {
        if (bullets[i].active) {
            clear_bullet(bullets[i]);
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0; // Deactivate bullet
            } else {
                // Check for collision
                for (int j = 0; j < NUM_ENEMIES; j++) {
                    if (check_collision(bullets[i], enemies[j])) {
                        bullets[i].active = 0; // Deactivate the bullet
                        enemies[j].x = -1; // Remove enemy
                        (*score) += 10; // Increment score
                    }
                }
                draw_bullet(bullets[i]);
            }
        }
    }
}

int check_collision(Bullet bullet, Enemy enemy) {
    return bullet.x == enemy.x && bullet.y == enemy.y;
}

void clean_up() {
    endwin();
}