//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: sophisticated
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BULLET_SPEED 1
#define ALIEN_SPEED 1

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int alive;
} Bullet;

typedef struct {
    int x, y;
    int alive;
} Alien;

void init();
void drawPlayer(Player player);
void drawBullet(Bullet bullet);
void drawAlien(Alien alien);
void processInput(Player *player, Bullet *bullet);
void moveBullet(Bullet *bullet);
void moveAliens(Alien aliens[], int alienCount);
void checkCollisions(Bullet *bullet, Alien aliens[], int alienCount);

int main() {
    init();

    Player player = {WIDTH / 2, HEIGHT - 1};
    Bullet bullet = {0, 0, 0};
    Alien aliens[10];
    int alienCount = 10;

    // Initialize aliens
    for (int i = 0; i < alienCount; ++i) {
        aliens[i].x = (i % 5) * 7 + 1; // Spread aliens
        aliens[i].y = (i / 5) * 2 + 1; // Rows
        aliens[i].alive = 1;
    }

    while (1) {
        clear();
        drawPlayer(player);

        // Draw the aliens
        for (int i = 0; i < alienCount; ++i) {
            if (aliens[i].alive) {
                drawAlien(aliens[i]);
            }
        }

        // Move bullet
        if (bullet.alive) {
            moveBullet(&bullet);
            drawBullet(bullet);
        }

        // Handle input
        processInput(&player, &bullet);

        // Move aliens
        moveAliens(aliens, alienCount);

        // Check collisions
        checkCollisions(&bullet, aliens, alienCount);

        refresh();
        usleep(100000); // Control game speed
    }

    endwin();
    return 0;
}

void init() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100); // Non-blocking input
}

void drawPlayer(Player player) {
    mvprintw(player.y, player.x, "A");
}

void drawBullet(Bullet bullet) {
    if (bullet.alive) {
        mvprintw(bullet.y, bullet.x, "|");
    }
}

void drawAlien(Alien alien) {
    if (alien.alive) {
        mvprintw(alien.y, alien.x, "M");
    }
}

void processInput(Player *player, Bullet *bullet) {
    int ch = getch();
    if (ch == KEY_LEFT && player->x > 0) {
        player->x--;
    } else if (ch == KEY_RIGHT && player->x < WIDTH - 1) {
        player->x++;
    } else if (ch == ' ' && !bullet->alive) {
        bullet->x = player->x;
        bullet->y = player->y - 1;
        bullet->alive = 1;
    }
}

void moveBullet(Bullet *bullet) {
    if (bullet->alive) {
        bullet->y -= BULLET_SPEED;
        if (bullet->y < 0) {
            bullet->alive = 0; // Bullet goes offscreen
        }
    }
}

void moveAliens(Alien aliens[], int alienCount) {
    for (int i = 0; i < alienCount; ++i) {
        if (aliens[i].alive) {
            aliens[i].y += ALIEN_SPEED;
            if (aliens[i].y >= HEIGHT) {
                aliens[i].alive = 0; // Alien goes offscreen
            }
        }
    }
}

void checkCollisions(Bullet *bullet, Alien aliens[], int alienCount) {
    for (int i = 0; i < alienCount; ++i) {
        if (aliens[i].alive && bullet->alive) {
            if (bullet->x == aliens[i].x && bullet->y == aliens[i].y) {
                bullet->alive = 0; // Bullet hit the alien
                aliens[i].alive = 0; // Alien is destroyed
            }
        }
    }
}