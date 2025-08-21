//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: post-apocalyptic
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5
#define BULLET_LIMIT 10
#define SPACE ' '
#define PLAYER 'A'
#define ENEMY 'X'
#define BULLET '|'

// Structures
typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
    int active;
} Bullet;

// Function prototypes
void initialize();
void cleanup();
void draw(Player player, Enemy enemies[], Bullet bullets[], int bulletCount);
void moveEnemies(Enemy enemies[]);
void moveBullets(Bullet bullets[], int bulletCount);
void shootBullet(Bullet bullets[], int *bulletCount, Player player);
void checkCollisions(Bullet bullets[], int *bulletCount, Enemy enemies[], int *score);
int isGameOver(Enemy enemies[]);

int main() {
    // Initialize game
    initialize();

    Player player = {WIDTH / 2, HEIGHT - 1};
    Enemy enemies[NUM_ENEMIES];
    Bullet bullets[BULLET_LIMIT];
    int bulletCount = 0, score = 0;

    // Initialize enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * 7 + 2;
        enemies[i].y = 1;
        enemies[i].alive = 1;
    }

    while (!isGameOver(enemies)) {
        draw(player, enemies, bullets, bulletCount);
        
        int ch = getch();
        switch(ch) {
            case KEY_LEFT:
                if (player.x > 0) player.x--;
                break;
            case KEY_RIGHT:
                if (player.x < WIDTH - 1) player.x++;
                break;
            case ' ':
                shootBullet(bullets, &bulletCount, player);
                break;
        }

        moveEnemies(enemies);
        moveBullets(bullets, bulletCount);
        checkCollisions(bullets, &bulletCount, enemies, &score);
        usleep(100000); // Game speed
    }

    mvprintw(HEIGHT / 2, (WIDTH - 15) / 2, "Game Over! Score: %d", score);
    refresh();
    getch();

    cleanup();
    return 0;
}

void initialize() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    timeout(100);
    srand(time(NULL));
    clear();
}

void cleanup() {
    endwin();
}

void draw(Player player, Enemy enemies[], Bullet bullets[], int bulletCount) {
    clear();
    mvaddch(player.y, player.x, PLAYER);

    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive)
            mvaddch(enemies[i].y, enemies[i].x, ENEMY);
    }

    for (int i = 0; i < bulletCount; i++) {
        if (bullets[i].active)
            mvaddch(bullets[i].y, bullets[i].x, BULLET);
    }

    refresh();
}

void moveEnemies(Enemy enemies[]) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
        }
    }
}

void moveBullets(Bullet bullets[], int bulletCount) {
    for (int i = 0; i < bulletCount; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0; // Make bullet inactive
            }
        }
    }
}

void shootBullet(Bullet bullets[], int *bulletCount, Player player) {
    if (*bulletCount < BULLET_LIMIT) {
        bullets[*bulletCount].x = player.x;
        bullets[*bulletCount].y = player.y - 1;
        bullets[*bulletCount].active = 1;
        (*bulletCount)++;
    }
}

void checkCollisions(Bullet bullets[], int *bulletCount, Enemy enemies[], int *score) {
    for (int e = 0; e < NUM_ENEMIES; e++) {
        if (enemies[e].alive) {
            for (int b = 0; b < *bulletCount; b++) {
                if (bullets[b].active && bullets[b].x == enemies[e].x && bullets[b].y == enemies[e].y) {
                    enemies[e].alive = 0; // Destroy enemy
                    bullets[b].active = 0; // Deactivate bullet
                    (*score) += 10; // Update score
                    break;
                }
            }
        }
    }
}

int isGameOver(Enemy enemies[]) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive && enemies[i].y >= HEIGHT) {
            return 1; // Game over
        }
    }
    return 0; // Game continues
}