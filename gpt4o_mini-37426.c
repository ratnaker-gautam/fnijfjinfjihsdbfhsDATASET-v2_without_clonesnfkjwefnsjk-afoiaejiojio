//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define ALIEN_COUNT 5
#define BULLET_COUNT 5

typedef struct {
    int x;
    int y;
    int alive;
} Alien;

typedef struct {
    int x;
    int y;
    int active;
} Bullet;

void init_aliens(Alien aliens[]) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].x = i * 5 + 1; // Spread out aliens
        aliens[i].y = 1;
        aliens[i].alive = 1; // Alive
    }
}

void init_bullets(Bullet bullets[]) {
    for (int i = 0; i < BULLET_COUNT; i++) {
        bullets[i].active = 0; // Inactive
    }
}

void draw_aliens(Alien aliens[]) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive) {
            mvprintw(aliens[i].y, aliens[i].x, "A");
        }
    }
}

void draw_bullets(Bullet bullets[]) {
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].active) {
            mvprintw(bullets[i].y, bullets[i].x, "|");
        }
    }
}

void draw_ship(int ship_x, int ship_y) {
    mvprintw(ship_y, ship_x, "^");
}

void move_bullets(Bullet bullets[], Alien aliens[]) {
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            // Check if bullet hits an alien
            for (int j = 0; j < ALIEN_COUNT; j++) {
                if (aliens[j].alive && aliens[j].x == bullets[i].x && aliens[j].y == bullets[i].y) {
                    aliens[j].alive = 0; // Alien hit
                    bullets[i].active = 0; // Deactivate bullet
                }
            }
            if (bullets[i].y < 0) {
                bullets[i].active = 0; // Deactivate bullet if it goes off-screen
            }
        }
    }
}

int main() {
    initscr();            // Start ncurses
    cbreak();             // Disable line buffering
    noecho();             // Do not echo pressed keys
    keypad(stdscr, TRUE); // Enable special keys to be captured
    nodelay(stdscr, TRUE); // Do not block for input
    srand(time(NULL));

    Alien aliens[ALIEN_COUNT];
    Bullet bullets[BULLET_COUNT];
    int ship_x = WIDTH / 2;
    int ship_y = HEIGHT - 1;
    int ch;
    init_aliens(aliens);
    init_bullets(bullets);

    while (1) {
        clear();
        draw_aliens(aliens);
        draw_bullets(bullets);
        draw_ship(ship_x, ship_y);
        refresh();

        // Input detection
        ch = getch();
        if (ch == 'q') break; // Quit on 'q'
        else if (ch == KEY_LEFT && ship_x > 0) ship_x--;
        else if (ch == KEY_RIGHT && ship_x < WIDTH - 1) ship_x++;
        else if (ch == ' ') {
            for (int i = 0; i < BULLET_COUNT; i++) {
                if (!bullets[i].active) {
                    bullets[i].x = ship_x;
                    bullets[i].y = ship_y - 1;
                    bullets[i].active = 1; // Activate bullet
                    break;
                }
            }
        }

        // Move bullets
        move_bullets(bullets, aliens);
        usleep(20000); // Control speed of game loop
    }

    endwin(); // Clean up ncurses
    return 0;
}