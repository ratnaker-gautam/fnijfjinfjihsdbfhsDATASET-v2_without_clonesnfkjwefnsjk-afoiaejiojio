//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ALIENS 5
#define ALIEN_CHAR 'A'
#define SHIP_CHAR '^'
#define BULLET_CHAR '|'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Ship;

typedef struct {
    int x, y;
    int active;
} Bullet;

typedef struct {
    int x, y;
} Alien;

void init();
void cleanup();
void draw(Ship ship, Bullet bullet, Alien aliens[], int num_aliens);
void update_bullet(Bullet *bullet);
void move_aliens(Alien aliens[], int num_aliens);
int check_collision(Bullet bullet, Alien aliens[], int num_aliens);
void erase_bullet(Bullet *bullet);

int main() {
    Ship ship = {WIDTH / 2, HEIGHT - 1};
    Bullet bullet = {0, 0, 0}; // inactive
    Alien aliens[NUM_ALIENS];
    srand(time(NULL));

    // Initialize aliens' positions
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = i * 7 + 2; // spaced evenly
        aliens[i].y = 1; // start at the top
    }

    init();

    while (1) {
        clear();
        draw(ship, bullet, aliens, NUM_ALIENS);
        refresh();

        int ch = getch();
        if (ch == 'q') break; // quit the game
        if (ch == KEY_LEFT && ship.x > 0) ship.x--;
        if (ch == KEY_RIGHT && ship.x < WIDTH - 1) ship.x++;
        if (ch == ' ' && !bullet.active) {
            bullet.x = ship.x;
            bullet.y = ship.y - 1;
            bullet.active = 1;
        }

        update_bullet(&bullet);
        move_aliens(aliens, NUM_ALIENS);
        
        if (check_collision(bullet, aliens, NUM_ALIENS)) {
            bullet.active = 0; // reset bullet
        }

        usleep(100000); // control game speed
    }

    cleanup();
    return 0;
}

void init() {
    initscr(); // Initialize ncurses
    noecho(); // Don't echo pressed keys
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys capture
    curs_set(0); // Hide the cursor
    srand(time(NULL));
}

void cleanup() {
    endwin(); // Clean up ncurses
}

void draw(Ship ship, Bullet bullet, Alien aliens[], int num_aliens) {
    mvaddch(ship.y, ship.x, SHIP_CHAR);
    if (bullet.active) {
        mvaddch(bullet.y, bullet.x, BULLET_CHAR);
    }
    for (int i = 0; i < num_aliens; i++) {
        if (aliens[i].y > 0) {
            mvaddch(aliens[i].y, aliens[i].x, ALIEN_CHAR);
        }
    }
}

void update_bullet(Bullet *bullet) {
    if (bullet->active) {
        bullet->y--;
        if (bullet->y < 0) {
            bullet->active = 0; // deactivate if it goes off screen
        }
    }
}

void move_aliens(Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        if (aliens[i].y > 0) {
            aliens[i].y++; // aliens move down each time
        }
    }
}

int check_collision(Bullet bullet, Alien aliens[], int num_aliens) {
    if (!bullet.active) return 0;

    for (int i = 0; i < num_aliens; i++) {
        if (aliens[i].y == bullet.y && aliens[i].x == bullet.x) {
            aliens[i].y = -1; // mark as destroyed
            bullet.active = 0; // deactivate bullet
            return 1; // hit detected
        }
    }
    return 0; // no hit
}