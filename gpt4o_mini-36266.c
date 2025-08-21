//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Alan Turing
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_INVADERS 5

typedef struct {
    int x, y;
} Invader;

typedef struct {
    int x, y;
    int alive;
} Missile;

void setup();
void draw_border();
void draw_invaders(Invader invaders[], int num_invaders);
void draw_missile(Missile *missile);
void update_missile(Missile *missile);
int check_collision(Invader invaders[], Missile *missile, int num_invaders);
void clear_missile(Missile *missile);

int main() {
    srand(time(NULL));
    setup();

    int score = 0;
    int ch;
    Invader invaders[NUM_INVADERS];
    Missile missile = {0, HEIGHT - 1, 0};
    int missile_fired = 0;

    // Initialize invaders
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].x = i * 8 + 2;
        invaders[i].y = 2;
    }

    while (1) {
        clear();
        draw_border();
        draw_invaders(invaders, NUM_INVADERS);

        if (missile_fired) {
            draw_missile(&missile);
            update_missile(&missile);
            if (check_collision(invaders, &missile, NUM_INVADERS)) {
                score += 10;
                missile_fired = 0; // Reset missile
                clear_missile(&missile);
            }
        }

        mvprintw(0, 2, "Score: %d", score);
        mvprintw(HEIGHT, 0, "Press 'q' to quit.");

        refresh();
        ch = getch();

        if (ch == 'q') break;
        if (ch == ' ') { // Space to shoot
            if (!missile_fired) {
                missile.x = WIDTH / 2;
                missile.y = HEIGHT - 2;
                missile.alive = 1;
                missile_fired = 1;
            }
        }
    }

    endwin();
    return 0;
}

void setup() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
}

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');
        mvaddch(HEIGHT, i, '-');
    }
    for (int i = 0; i <= HEIGHT; i++) {
        mvaddch(i, 0, '|');
        mvaddch(i, WIDTH - 1, '|');
    }
}

void draw_invaders(Invader invaders[], int num_invaders) {
    for (int i = 0; i < num_invaders; i++) {
        mvaddch(invaders[i].y, invaders[i].x, 'V');
    }
}

void draw_missile(Missile *missile) {
    if (missile->alive) {
        mvaddch(missile->y, missile->x, '|');
    }
}

void update_missile(Missile *missile) {
    if (missile->alive) {
        if (missile->y > 1) {
            missile->y--;
        } else {
            missile->alive = 0; // Remove missile if off screen
        }
    }
}

int check_collision(Invader invaders[], Missile *missile, int num_invaders) {
    for (int i = 0; i < num_invaders; i++) {
        if (invaders[i].x == missile->x && invaders[i].y == missile->y) {
            // Reset invader
            invaders[i].x = -1; // Setup outside view as a kill
            return 1;
        }
    }
    return 0; // No collision
}

void clear_missile(Missile *missile) {
    missile->alive = 0;
    missile->x = 0;
    missile->y = 0;
}