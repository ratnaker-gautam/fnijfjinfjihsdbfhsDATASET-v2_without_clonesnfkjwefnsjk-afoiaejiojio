//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ALIENS 20
#define ALIEN_SYMBOL 'A'
#define PLAYER_SYMBOL '>'
#define BULLET_SYMBOL '|'

typedef struct {
    int x, y;
    bool alive;
} Alien;

typedef struct {
    int x, y;
    bool active;
} Bullet;

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        mvprintw(0, i, "-");
        mvprintw(HEIGHT-1, i, "-");
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i, 0, "|");
        mvprintw(i, WIDTH-1, "|");
    }
}

void spawn_aliens(Alien aliens[], int count) {
    for (int i = 0; i < count; i++) {
        aliens[i].x = rand() % (WIDTH - 2) + 1;
        aliens[i].y = rand() % 5 + 1; // spawn on top
        aliens[i].alive = true;
    }
}

void draw_aliens(Alien aliens[], int count) {
    for (int i = 0; i < count; i++) {
        if (aliens[i].alive) {
            mvprintw(aliens[i].y, aliens[i].x, "%c", ALIEN_SYMBOL);
        }
    }
}

void draw_player(int player_x, int player_y) {
    mvprintw(player_y, player_x, "%c", PLAYER_SYMBOL);
}

void fire_bullet(Bullet *bullet, int player_x, int player_y) {
    bullet->x = player_x;
    bullet->y = player_y - 1; // shoot upwards
    bullet->active = true;
}

void move_bullet(Bullet *bullet) {
    if (bullet->active) {
        bullet->y--;
    }
    if (bullet->y < 1) {
        bullet->active = false;
    }
}

void update_aliens(Alien aliens[], int count) {
    for (int i = 0; i < count; i++) {
        if (aliens[i].alive) {
            aliens[i].y += 1; // move downwards
            if (aliens[i].y >= HEIGHT - 1) {
                aliens[i].alive = false; // alien reaches the bottom
            }
        }
    }
}

bool check_collision(Bullet bullet, Alien aliens[], int count) {
    if (!bullet.active) return false;

    for (int i = 0; i < count; i++) {
        if (aliens[i].alive && bullet.x == aliens[i].x && bullet.y == aliens[i].y) {
            aliens[i].alive = false; // hit an alien
            bullet.active = false;    // bullet disappears
            return true;
        }
    }
    return false;
}

int main() {
    int player_x = WIDTH / 2, player_y = HEIGHT - 2;
    char input;
    bool game_running = true;

    Alien aliens[MAX_ALIENS];
    Bullet bullet = {0, 0, false};
    
    srand(time(NULL));
    initscr();
    curs_set(0);
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(100);

    spawn_aliens(aliens, MAX_ALIENS);
    
    while (game_running) {
        clear();
        draw_border();
        draw_aliens(aliens, MAX_ALIENS);
        draw_player(player_x, player_y);
        
        if (bullet.active) {
            mvprintw(bullet.y, bullet.x, "%c", BULLET_SYMBOL);
            move_bullet(&bullet);
            check_collision(bullet, aliens, MAX_ALIENS);
        }
        
        refresh();
        
        input = getch();
        switch (input) {
            case 'a': // move left
                if (player_x > 1) player_x--;
                break;
            case 'd': // move right
                if (player_x < WIDTH - 2) player_x++;
                break;
            case ' ': // shoot
                if (!bullet.active) fire_bullet(&bullet, player_x, player_y);
                break;
            case 'q': // quit
                game_running = false;
                break;
        }

        update_aliens(aliens, MAX_ALIENS);

        // Check for alien elimination
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].alive && aliens[i].y == player_y) {
                game_running = false; // alien hit player
            }
        }
    }

    endwin();
    printf("Game Over! You survived!\n");
    return 0;
}