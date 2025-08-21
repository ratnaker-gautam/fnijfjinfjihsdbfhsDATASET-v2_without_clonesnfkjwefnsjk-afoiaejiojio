//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: authentic
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ALIENS 5
#define ALIEN_CHAR 'A'
#define PLAYER_CHAR 'v'
#define BULLET_CHAR '|'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int active; // 0 if inactive, 1 if active
} Bullet;

typedef struct {
    int x, y;
    int active; // 0 if inactive, 1 if active
} Alien;

void setupGame(Player *player, Bullet *bullet, Alien aliens[]) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    bullet->active = 0;
    
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = rand() % (HEIGHT / 2);
        aliens[i].active = 1;
    }
}

void draw(Player player, Bullet bullet, Alien aliens[]) {
    clear();
    mvaddch(player.y, player.x, PLAYER_CHAR);
    
    if (bullet.active) {
        mvaddch(bullet.y, bullet.x, BULLET_CHAR);
    }

    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].active) {
            mvaddch(aliens[i].y, aliens[i].x, ALIEN_CHAR);
        }
    }

    refresh();
}

void moveBullet(Bullet *bullet) {
    if (bullet->active) {
        bullet->y--;
        if (bullet->y < 0) {
            bullet->active = 0; // Deactivate bullet if it goes off-screen
        }
    }
}

void checkCollision(Bullet *bullet, Alien aliens[]) {
    if (bullet->active) {
        for (int i = 0; i < NUM_ALIENS; i++) {
            if (aliens[i].active && bullet->x == aliens[i].x && bullet->y == aliens[i].y) {
                aliens[i].active = 0; // Deactivate alien on bullet hit
                bullet->active = 0;    // Deactivate bullet
                break;
            }
        }
    }
}

void moveAliens(Alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].active) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                aliens[i].y = 0; // Respawn alien to the top
                aliens[i].x = rand() % WIDTH; // Random horizontal position
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);

    Player player;
    Bullet bullet;
    Alien aliens[NUM_ALIENS];
    setupGame(&player, &bullet, aliens);

    while (1) {
        draw(player, bullet, aliens);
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
                return 0; // Quit game
        }

        moveBullet(&bullet);
        checkCollision(&bullet, aliens);
        moveAliens(aliens);
        usleep(100000); // sleep for 100ms
    }

    endwin();
    return 0;
}