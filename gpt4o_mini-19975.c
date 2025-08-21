//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ALIENS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Alien;

typedef struct {
    Position pos;
    int alive;
} Bullet;

void init_alien(Alien *alien, int x, int y) {
    alien->pos.x = x;
    alien->pos.y = y;
    alien->alive = 1;
}

void init_bullet(Bullet *bullet, int x, int y) {
    bullet->pos.x = x;
    bullet->pos.y = y;
    bullet->alive = 1;
}

void move_alien(Alien *alien) {
    if (alien->alive) {
        alien->pos.y++;
        if (alien->pos.y >= HEIGHT) {
            alien->alive = 0; // Alien reached the bottom
        }
    }
}

void move_bullet(Bullet *bullet) {
    if (bullet->alive) {
        bullet->pos.y--;
        if (bullet->pos.y < 0) {
            bullet->alive = 0; // Bullet left the screen
        }
    }
}

void draw(Alien *aliens, int num_aliens, Bullet *bullets, int num_bullets, Position ship) {
    clear();
    
    // Draw aliens
    for (int i = 0; i < num_aliens; i++) {
        if (aliens[i].alive) {
            mvaddch(aliens[i].pos.y, aliens[i].pos.x, 'A');
        }
    }

    // Draw bullets
    for (int i = 0; i < num_bullets; i++) {
        if (bullets[i].alive) {
            mvaddch(bullets[i].pos.y, bullets[i].pos.x, '|');
        }
    }
    
    // Draw player's ship
    mvaddch(ship.y, ship.x, '^');

    refresh();
}

int main() {
    initscr();             // Initialize the window
    noecho();              // Don't print input
    cbreak();              // Disable line buffering
    curs_set(0);          // Hide the cursor
    nodelay(stdscr, TRUE); // Non-blocking input

    Position ship = {WIDTH / 2, HEIGHT - 1};
    Alien aliens[NUM_ALIENS];
    Bullet bullets[NUM_ALIENS]; // One bullet per alien
    for (int i = 0; i < NUM_ALIENS; i++) {
        init_alien(&aliens[i], i * 5 + 2, 0);
        init_bullet(&bullets[i], ship.x, ship.y - 1);
    }

    int game_over = 0;
    while (!game_over) {
        draw(aliens, NUM_ALIENS, bullets, NUM_ALIENS, ship);

        for (int i = 0; i < NUM_ALIENS; i++) {
            move_alien(&aliens[i]);
            if (!aliens[i].alive) {
                game_over = 1; // Game over if an alien reaches the bottom
            }
        }

        int ch = getch();
        switch (ch) {
            case KEY_RIGHT:
                if (ship.x < WIDTH - 1) ship.x++;
                break;
            case KEY_LEFT:
                if (ship.x > 0) ship.x--;
                break;
            case ' ':
                for (int i = 0; i < NUM_ALIENS; i++) {
                    if (!bullets[i].alive) {
                        init_bullet(&bullets[i], ship.x, ship.y - 1);
                        break;
                    }
                }
                break;
        }

        for (int i = 0; i < NUM_ALIENS; i++) {
            if (bullets[i].alive) {
                move_bullet(&bullets[i]);
                if (bullets[i].pos.y == aliens[i].pos.y && bullets[i].pos.x == aliens[i].pos.x) {
                    aliens[i].alive = 0; // Alien hit
                    bullets[i].alive = 0; // Bullet used
                }
            }
        }

        usleep(100000); // Slow down the game loop
    }

    endwin(); // End ncurses mode
    printf("Game Over!\n");
    return 0;
}