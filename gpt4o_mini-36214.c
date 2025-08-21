//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define SCREEN_WIDTH 40
#define SCREEN_HEIGHT 20
#define NUM_ENEMIES 10
#define PLAYER_ICON 'A'
#define ENEMY_ICON 'V'
#define BULLET_ICON '^'
#define EMPTY_ICON ' '

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

typedef struct {
    int x, y;
    int active; // 0 for inactive, 1 for active
} Bullet;

void initializePlayer(Player *player) {
    player->x = SCREEN_WIDTH / 2;
    player->y = SCREEN_HEIGHT - 1;
}

void initializeEnemies(Enemy *enemies) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * 4 + 2;
        enemies[i].y = 1;
    }
}

void initializeBullet(Bullet *bullet) {
    bullet->x = -1;
    bullet->y = -1;
    bullet->active = 0;
}

void drawScreen(const Player *player, const Enemy *enemies, const Bullet *bullet) {
    system("clear"); // Clear the screen
    
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            if (y == player->y && x == player->x) {
                putchar(PLAYER_ICON);
            } else if (bullet->active && y == bullet->y && x == bullet->x) {
                putchar(BULLET_ICON);
            } else {
                int enemy_found = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (y == enemies[i].y && x == enemies[i].x) {
                        putchar(ENEMY_ICON);
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    putchar(EMPTY_ICON);
                }
            }
        }
        putchar('\n');
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf, ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void handleInput(Player *player, Bullet *bullet) {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player->x > 0) player->x--; // Move left
        if (ch == 'd' && player->x < SCREEN_WIDTH - 1) player->x++; // Move right
        if (ch == ' ' && !bullet->active) { // Shoot bullet
            bullet->x = player->x;
            bullet->y = player->y - 1;
            bullet->active = 1;
        }
    }
}

void updateBullet(Bullet *bullet) {
    if (bullet->active) {
        bullet->y--;
        if (bullet->y < 0) {
            bullet->active = 0; // Reset bullet if it goes off-screen
        }
    }
}

void checkCollisions(Bullet *bullet, Enemy *enemies) {
    if (!bullet->active) return;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (bullet->x == enemies[i].x && bullet->y == enemies[i].y) {
            bullet->active = 0; // Deactivate bullet
            enemies[i].y = -1;  // "Remove" enemy off-screen
            break;
        }
    }
}

int main() {
    Player player;
    Enemy enemies[NUM_ENEMIES];
    Bullet bullet;

    initializePlayer(&player);
    initializeEnemies(enemies);
    initializeBullet(&bullet);

    while (1) {
        drawScreen(&player, enemies, &bullet);
        handleInput(&player, &bullet);
        updateBullet(&bullet);
        checkCollisions(&bullet, enemies);
        usleep(150000); // Sleep for a short duration to control game speed
    }

    return 0;
}