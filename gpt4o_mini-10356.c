//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define MAX_INVADERS 10
#define MAX_BULLETS 100
#define INVADER_CHAR 'V'
#define PLAYER_CHAR '^'
#define BULLET_CHAR '|'
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24

typedef struct {
    int x, y;
    int alive;
} Invader;

typedef struct {
    int x, y;
    int alive;
} Bullet;

Invader invaders[MAX_INVADERS];
Bullet bullets[MAX_BULLETS];
int player_x, player_y;

void init_game() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x = rand() % SCREEN_WIDTH;
        invaders[i].y = rand() % (SCREEN_HEIGHT / 2);
        invaders[i].alive = 1; // All invaders are alive
    }
    player_x = SCREEN_WIDTH / 2;
    player_y = SCREEN_HEIGHT - 1;
    for (int i = 0; i < MAX_BULLETS; i++) {
        bullets[i].alive = 0; // All bullets are dead
    }
}

void draw() {
    clear();
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].alive) {
            mvaddch(invaders[i].y, invaders[i].x, INVADER_CHAR);
        }
    }
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].alive) {
            mvaddch(bullets[i].y, bullets[i].x, BULLET_CHAR);
        }
    }
    mvaddch(player_y, player_x, PLAYER_CHAR);
    refresh();
}

void update_bullets() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].alive) {
            bullets[i].y--; // Move bullet up
            if (bullets[i].y < 0) {
                bullets[i].alive = 0; // Bullet goes out of bounds
            }
            // Check for collision with invaders
            for (int j = 0; j < MAX_INVADERS; j++) {
                if (invaders[j].alive && bullets[i].x == invaders[j].x && bullets[i].y == invaders[j].y) {
                    invaders[j].alive = 0; // Hit the invader
                    bullets[i].alive = 0; // Bullet disappears
                }
            }
        }
    }
}

void shoot_bullet() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].alive) {
            bullets[i].x = player_x;
            bullets[i].y = player_y - 1;
            bullets[i].alive = 1; // Bullet is now alive
            break;
        }
    }
}

int main() {
    initscr(); // Start ncurses mode
    noecho(); // Don't echo input
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE); // Don't block on getch()
    srand(time(NULL));

    init_game();
    while (1) {
        draw();
        int ch = getch();
        if (ch == 'q') break; // Quit game
        if (ch == KEY_LEFT && player_x > 0) {
            player_x--;
        } else if (ch == KEY_RIGHT && player_x < SCREEN_WIDTH - 1) {
            player_x++;
        } else if (ch == ' ') {
            shoot_bullet(); // Shoot bullet
        }

        update_bullets();
        usleep(100000); // Sleep for 100ms
    }

    endwin(); // End ncurses mode
    return 0;
}