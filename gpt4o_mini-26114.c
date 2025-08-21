//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: active
#include <ncurses.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_ENEMIES 5
#define ENEMY_CHAR 'A'
#define PLAYER_CHAR '^'
#define BULLET_CHAR '|'
#define SCREEN_WIDTH 40
#define SCREEN_HEIGHT 20

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
    int active;
} Bullet;

typedef struct {
    int x;
    int y;
    int active;
} Enemy;

void init_game(Player *player, Bullet *bullets, Enemy *enemies) {
    player->x = SCREEN_WIDTH / 2;
    player->y = SCREEN_HEIGHT - 1;

    for (int i = 0; i < 1; i++) {
        bullets[i].active = 0;
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % SCREEN_WIDTH;
        enemies[i].y = rand() % SCREEN_HEIGHT / 2;
        enemies[i].active = 1;
    }
}

void draw(Player player, Bullet *bullets, Enemy *enemies) {
    clear();
    mvaddch(player.y, player.x, PLAYER_CHAR);

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].active) {
            mvaddch(enemies[i].y, enemies[i].x, ENEMY_CHAR);
        }
    }

    for (int i = 0; i < 1; i++) {
        if (bullets[i].active) {
            mvaddch(bullets[i].y, bullets[i].x, BULLET_CHAR);
        }
    }

    refresh();
}

void update_bullets(Bullet *bullets) {
    for (int i = 0; i < 1; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0;
            }
        }
    }
}

void check_collision(Bullet *bullets, Enemy *enemies) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].active) {
            for (int j = 0; j < 1; j++) {
                if (bullets[j].active && bullets[j].x == enemies[i].x && bullets[j].y == enemies[i].y) {
                    bullets[j].active = 0;
                    enemies[i].active = 0;
                }
            }
        }
    }
}

int main() {
    Player player;
    Bullet bullets[1]; // Only supporting 1 bullet for this simple game
    Enemy enemies[MAX_ENEMIES];

    initscr();
    noecho();
    cbreak();
    curs_set(FALSE);
    srand(time(NULL));

    init_game(&player, bullets, enemies);

    int ch;
    while (1) {
        draw(player, bullets, enemies);
        ch = getch();

        if (ch == 'q') break; // Quit game
        if (ch == KEY_LEFT && player.x > 0) player.x--;
        if (ch == KEY_RIGHT && player.x < SCREEN_WIDTH - 1) player.x++;
        if (ch == ' ' && !bullets[0].active) {
            bullets[0].x = player.x;
            bullets[0].y = player.y - 1;
            bullets[0].active = 1;
        }

        update_bullets(bullets);
        check_collision(bullets, enemies);

        usleep(100000); // Control speed of the game
    }

    endwin(); // End ncurses mode
    return 0;
}