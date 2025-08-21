//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: high level of detail
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 30
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
    int alive;
} Player;

typedef struct {
    int x, y;
    int active;
} Bullet;

Player player;
Bullet bullets[3];
Enemy enemies[MAX_ENEMIES];
int enemy_count = 5;
int score = 0;

void init_game();
void draw_player();
void draw_enemies();
void draw_bullets();
void update_bullets();
void spawn_enemies();
void move_enemies();
int check_collision();

int main() {
    init_game();
    spawn_enemies();
    
    int ch;
    while ((ch = getch()) != 'q') {
        clear();
        
        if (ch == 'a' && player.x > 0) {
            player.x--;
        } else if (ch == 'd' && player.x < SCREEN_WIDTH - 1) {
            player.x++;
        } else if (ch == ' ') {
            for (int i = 0; i < 3; i++) {
                if (!bullets[i].active) {
                    bullets[i].x = player.x;
                    bullets[i].y = player.y - 1;
                    bullets[i].active = 1;
                    break;
                }
            }
        }

        update_bullets();
        move_enemies();
        draw_player();
        draw_enemies();
        draw_bullets();
        mvprintw(21, 0, "Score: %d", score);
        refresh();
        usleep(100000); // Pause for a short time
    }
    
    endwin();
    return 0;
}

void init_game() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    
    player.x = SCREEN_WIDTH / 2;
    player.y = SCREEN_HEIGHT - 1;
    player.alive = 1;

    for (int i = 0; i < 3; i++) {
        bullets[i].active = 0;
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].alive = 0;
    }
    srand(time(NULL));
}

void draw_player() {
    if (player.alive) {
        mvprintw(player.y, player.x, "A");
    }
}

void spawn_enemies() {
    for (int i = 0; i < enemy_count; i++) {
        enemies[i].x = rand() % SCREEN_WIDTH;
        enemies[i].y = rand() % (SCREEN_HEIGHT / 2);
        enemies[i].alive = 1;
    }
}

void draw_enemies() {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].alive) {
            mvprintw(enemies[i].y, enemies[i].x, "V");
        }
    }
}

void draw_bullets() {
    for (int i = 0; i < 3; i++) {
        if (bullets[i].active) {
            mvprintw(bullets[i].y, bullets[i].x, "|");
        }
    }
}

void update_bullets() {
    for (int i = 0; i < 3; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0;
            } else {
                // Check for collision with enemies
                for (int j = 0; j < enemy_count; j++) {
                    if (enemies[j].alive && bullets[i].x == enemies[j].x && bullets[i].y == enemies[j].y) {
                        bullets[i].active = 0; // Deactivate bullet
                        enemies[j].alive = 0; // Deactivate enemy
                        score += 10; // Increase score
                    }
                }
            }
        }
    }
}

void move_enemies() {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= SCREEN_HEIGHT) {
                enemies[i].alive = 0; // Deactivate enemy if it goes out of bounds
            }
        }
    }
}