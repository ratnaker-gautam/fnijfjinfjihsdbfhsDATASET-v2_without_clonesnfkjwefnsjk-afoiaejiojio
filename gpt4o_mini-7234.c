//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define ALIEN_COUNT 5
#define BULLET_COUNT 5

typedef struct {
    int x, y;
    int alive;
} Alien;

typedef struct {
    int x, y;
    int active;
} Bullet;

typedef struct {
    int x, y;
} Player;

void init_game(Player *player, Alien aliens[], Bullet bullets[]) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    
    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].x = i * 8 + 3;
        aliens[i].y = 1;
        aliens[i].alive = 1;
    }

    for (int i = 0; i < BULLET_COUNT; i++) {
        bullets[i].active = 0;
    }
}

void draw(Player player, Alien aliens[], Bullet bullets[]) {
    clear();
    mvprintw(player.y, player.x, "A"); // Draw player

    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive) {
            mvprintw(aliens[i].y, aliens[i].x, "V"); // Draw aliens
        }
    }

    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].active) {
            mvprintw(bullets[i].y, bullets[i].x, "|"); // Draw bullets
        }
    }

    refresh();
}

void move_bullets(Bullet bullets[]) {
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0;
            }
        }
    }
}

void shoot_bullet(Player player, Bullet bullets[]) {
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (!bullets[i].active) {
            bullets[i].x = player.x;
            bullets[i].y = player.y - 1;
            bullets[i].active = 1;
            break;
        }
    }
}

void update_aliens(Alien aliens[]) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                aliens[i].alive = 0; // Mark as dead if at bottom
            }
        }
    }
}

int check_collision(Bullet bullets[], Alien aliens[]) {
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].active) {
            for (int j = 0; j < ALIEN_COUNT; j++) {
                if (aliens[j].alive && bullets[i].x == aliens[j].x && bullets[i].y == aliens[j].y) {
                    aliens[j].alive = 0;
                    bullets[i].active = 0; // Bullet consumed
                    return 1; // Collision occurred
                }
            }
        }
    }
    return 0;
}

int main() {
    Player player;
    Alien aliens[ALIEN_COUNT];
    Bullet bullets[BULLET_COUNT];

    initscr(); // Start ncurses mode
    noecho(); // Don't echo input
    cbreak(); // Don't buffer input until newline
    keypad(stdscr, TRUE); // Enable function keys and arrow keys
    nodelay(stdscr, TRUE); // Make getch() non-blocking
    curs_set(0); // Hide cursor

    init_game(&player, aliens, bullets);

    while (1) {
        draw(player, aliens, bullets);
        move_bullets(bullets);
        update_aliens(aliens);
        check_collision(bullets, aliens);

        int ch = getch();
        switch (ch) {
            case KEY_LEFT:
                if (player.x > 0) player.x--;
                break;
            case KEY_RIGHT:
                if (player.x < WIDTH - 1) player.x++;
                break;
            case ' ':
                shoot_bullet(player, bullets);
                break;
            case 'q':
                endwin();
                exit(0);
                break;
        }

        usleep(100000); // Sleep for 0.1 seconds
    }

    endwin(); // End ncurses mode
    return 0;
}