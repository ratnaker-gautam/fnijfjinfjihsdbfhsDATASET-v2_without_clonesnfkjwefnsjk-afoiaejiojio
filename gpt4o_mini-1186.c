//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int active;
} Bullet;

typedef struct {
    int x, y;
    int active;
} Invader;

Player player;
Bullet bullet;
Invader invaders[5];

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    bullet.active = 0;

    for (int i = 0; i < 5; i++) {
        invaders[i].x = (i * 7) + 1;
        invaders[i].y = 1;
        invaders[i].active = 1;
    }
}

void draw_player() {
    mvprintw(player.y, player.x, "<=>");
}

void draw_bullet() {
    if (bullet.active) {
        mvprintw(bullet.y, bullet.x, "|");
    }
}

void draw_invaders() {
    for (int i = 0; i < 5; i++) {
        if (invaders[i].active) {
            mvprintw(invaders[i].y, invaders[i].x, "[]");
        }
    }
}

void move_bullet() {
    if (bullet.active) {
        bullet.y--;
        if (bullet.y < 0) {
            bullet.active = 0;
        }
    }
}

void check_bullet_collision() {
    for (int i = 0; i < 5; i++) {
        if (invaders[i].active && bullet.active &&
            bullet.x >= invaders[i].x && bullet.x <= invaders[i].x + 1 &&
            bullet.y == invaders[i].y) {
            invaders[i].active = 0;
            bullet.active = 0;
        }
    }
}

void move_invaders() {
    for (int i = 0; i < 5; i++) {
        if (invaders[i].active) {
            invaders[i].y++;
            if (invaders[i].y >= HEIGHT) {
                player.y++; // Game over condition
            }
        }
    }
}

int main() {
    initscr(); // Start ncurses mode
    noecho(); // Don't echo keystrokes
    cbreak(); // Disable line buffering
    nodelay(stdscr, TRUE); // Don't block on getch()
    curs_set(FALSE); // Hide cursor

    init_game();
    
    while (1) {
        clear(); // Clear the screen
        draw_player();
        draw_bullet();
        draw_invaders();
        
        move_bullet();
        check_bullet_collision();
        move_invaders();

        if (player.y >= HEIGHT) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 9, "GAME OVER!");
            refresh();
            sleep(2);
            break;
        }

        refresh(); // Refresh the screen

        int ch = getch();
        if (ch == KEY_LEFT && player.x > 0) {
            player.x--;
        } else if (ch == KEY_RIGHT && player.x < WIDTH - 4) {
            player.x++;
        } else if (ch == ' ' && !bullet.active) {
            bullet.active = 1;
            bullet.x = player.x + 1;
            bullet.y = player.y - 1;
        }

        usleep(100000); // Control game speed
    }
    
    endwin(); // End ncurses mode
    return 0;
}