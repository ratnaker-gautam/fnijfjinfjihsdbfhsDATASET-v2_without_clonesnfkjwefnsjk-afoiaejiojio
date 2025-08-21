//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: irregular
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_INVADERS 10
#define INVADER_SYMBOL 'X'
#define PLAYER_SYMBOL '^'
#define BULLET_SYMBOL '|'
#define SCREEN_WIDTH 40
#define SCREEN_HEIGHT 20

typedef struct {
    int x, y;
    int alive;
} Invader;

typedef struct {
    int x, y;
    int active;
} Bullet;

Invader invaders[NUM_INVADERS];
Bullet bullet;

void init() {
    initscr(); // Start curses mode
    cbreak(); // Disable line buffering
    noecho(); // Do not echo pressed keys
    keypad(stdscr, TRUE); // Enable special keys
    nodelay(stdscr, TRUE); // Make getch() non-blocking
    curs_set(0); // Hide cursor
    srand(time(NULL)); // Seed random generator
}

void draw_bullet() {
    if (bullet.active) {
        mvaddch(bullet.y, bullet.x, BULLET_SYMBOL);
    }
}

void refresh_bullet() {
    if (bullet.active) {
        mvaddch(bullet.y, bullet.x, ' '); // Clear previous bullet position
        bullet.y--;
        if (bullet.y < 1) bullet.active = 0; // Deactivate if out of screen
    }
}

void spawn_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (!invaders[i].alive) {
            invaders[i].x = rand() % (SCREEN_WIDTH - 2) + 1;
            invaders[i].y = 1; // Spawn at top
            invaders[i].alive = 1;
            break;
        }
    }
}

void draw_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].alive) {
            mvaddch(invaders[i].y, invaders[i].x, INVADER_SYMBOL);
        }
    }
}

void refresh_invaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].alive) {
            if (invaders[i].y < SCREEN_HEIGHT - 1) {
                mvaddch(invaders[i].y, invaders[i].x, ' '); // Clear previous invader position
                invaders[i].y++;
                mvaddch(invaders[i].y, invaders[i].x, INVADER_SYMBOL); // Draw in new position
            } else {
                invaders[i].alive = 0; // Mark as not alive if it reaches bottom
            }
        }
    }
}

void check_collisions() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        if (invaders[i].alive && bullet.active &&
            invaders[i].x == bullet.x && invaders[i].y == bullet.y) {
            invaders[i].alive = 0; // Kill invader
            bullet.active = 0; // Deactivate bullet
        }
    }
}

void game_over() {
    clear();
    mvprintw(SCREEN_HEIGHT / 2, (SCREEN_WIDTH / 2) - 5, "GAME OVER");
    refresh();
    usleep(2000000); // Wait for 2 seconds
}

void cleanup() {
    endwin(); // End curses mode
}

int main() {
    init();

    int player_x = SCREEN_WIDTH / 2;
    bullet.active = 0;

    while (1) {
        clear();
        mvaddch(SCREEN_HEIGHT - 1, player_x, PLAYER_SYMBOL); // Draw player

        if (bullet.active) {
            refresh_bullet();
        }

        draw_invaders();
        draw_bullet();

        check_collisions();

        if (rand() % 10 < 2) { // Randomly spawn invaders
            spawn_invaders();
        }

        refresh_invaders();

        int ch = getch(); // Get user input
        if (ch == 'q') break; // Quit
        if (ch == ' ') { // Shoot bullet
            if (!bullet.active) {
                bullet.x = player_x;
                bullet.y = SCREEN_HEIGHT - 2;
                bullet.active = 1; // Activate bullet
            }
        }
        
        if (bullet.active) {
            usleep(100000); // Control bullet speed
        } else {
            usleep(10000); // Control game speed
        }

        if (bullet.active || rand() % 10 < 2) { // If bullet in play or spawn invaders
            continue;
        }
        
        if (!bullet.active) {
            game_over();
            break; // Stop game if invader reaches the player
        }
    }

    cleanup();
    return 0;
}