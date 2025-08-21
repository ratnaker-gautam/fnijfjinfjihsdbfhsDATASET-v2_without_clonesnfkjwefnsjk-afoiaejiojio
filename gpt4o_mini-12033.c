//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
} Entity;

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');
        mvaddch(HEIGHT - 1, i, '-');
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvaddch(i, 0, '|');
        mvaddch(i, WIDTH - 1, '|');
    }
}

void draw_entity(Entity *entity, char symbol) {
    mvaddch(entity->y, entity->x, symbol);
}

void clear_entity(Entity *entity) {
    mvaddch(entity->y, entity->x, ' ');
}

void move_entity(Entity *entity, int dx, int dy) {
    entity->x += dx;
    entity->y += dy;
}

int collision(Entity *a, Entity *b) {
    return a->x == b->x && a->y == b->y;
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    curs_set(0);
    timeout(100); // Non-blocking input
    keypad(stdscr, TRUE);

    Entity player = {WIDTH / 2, HEIGHT - 2};
    Entity enemies[NUM_ENEMIES];
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % (WIDTH - 2) + 1;
        enemies[i].y = i + 1;
    }

    int ch;
    while (1) {
        clear();
        draw_border();
        draw_entity(&player, '^');

        for (int i = 0; i < NUM_ENEMIES; i++) {
            draw_entity(&enemies[i], 'M');
            enemies[i].y++;
            if (enemies[i].y >= HEIGHT - 1) {
                mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "GAME OVER!");
                refresh();
                usleep(2000000);
                endwin();
                return 0;
            }
        }

        refresh();
        ch = getch();

        switch (ch) {
            case KEY_LEFT:
                if (player.x > 1) {
                    clear_entity(&player);
                    move_entity(&player, -1, 0);
                }
                break;
            case KEY_RIGHT:
                if (player.x < WIDTH - 2) {
                    clear_entity(&player);
                    move_entity(&player, 1, 0);
                }
                break;
            case 'q':
                endwin();
                return 0;
        }

        // Check for collisions
        for (int i = 0; i < NUM_ENEMIES; i++) {
            if (collision(&player, &enemies[i])) {
                mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "GAME OVER!");
                refresh();
                usleep(2000000);
                endwin();
                return 0;
            }
        }

        usleep(50000);
    }

    endwin();
    return 0;
}