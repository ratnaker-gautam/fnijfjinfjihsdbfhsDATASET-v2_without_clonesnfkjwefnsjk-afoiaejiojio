//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
} Entity;

void init_game();
void draw_border();
void draw_entity(Entity entity, char symbol);
void clear_entity(Entity entity);
void move_player(Entity *player, int direction);
void move_enemies(Entity enemies[], int enemy_count);
int collision(Entity a, Entity b);
int check_boundaries(Entity entity);
void game_over();

Entity player;
Entity enemies[NUM_ENEMIES];
int score = 0;
int running = 1;

int main() {
    init_game();

    while (running) {
        int ch = getch();
        switch (ch) {
            case KEY_LEFT:
                move_player(&player, -1);
                break;
            case KEY_RIGHT:
                move_player(&player, 1);
                break;
            case ' ':
                // Shooting logic here (to be implemented)
                break;
            case 'q':
                running = 0; // Quit the game
                break;
        }

        // Move enemies towards the player
        move_enemies(enemies, NUM_ENEMIES);

        // Redraw everything
        clear();
        draw_border();
        draw_entity(player, '^');
        for (int i = 0; i < NUM_ENEMIES; ++i) {
            draw_entity(enemies[i], 'V');
        }
        mvprintw(0, WIDTH + 2, "Score: %d", score);
        refresh();
        usleep(100000);
    }

    game_over();
    return 0;
}

void init_game() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);

    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    // Initialize enemies
    for (int i = 0; i < NUM_ENEMIES; ++i) {
        enemies[i].x = i * 5 + 2;
        enemies[i].y = 1;
    }
}

void draw_border() {
    for (int x = 0; x <= WIDTH; x++) {
        mvaddch(0, x, '#');
        mvaddch(HEIGHT + 1, x, '#');
    }
    for (int y = 0; y <= HEIGHT; y++) {
        mvaddch(y, 0, '#');
        mvaddch(y, WIDTH, '#');
    }
}

void draw_entity(Entity entity, char symbol) {
    mvaddch(entity.y, entity.x, symbol);
}

void clear_entity(Entity entity) {
    mvaddch(entity.y, entity.x, ' ');
}

void move_player(Entity *player, int direction) {
    player->x += direction;
    if (check_boundaries(*player)) {
        player->x -= direction; // Revert if out of bounds
    }
}

void move_enemies(Entity enemies[], int enemy_count) {
    for (int i = 0; i < enemy_count; ++i) {
        enemies[i].y++;
        if (collision(enemies[i], player)) {
            running = 0; // Game over if enemy collides with player
        }
    }
}

int collision(Entity a, Entity b) {
    return a.x == b.x && a.y == b.y;
}

int check_boundaries(Entity entity) {
    return entity.x < 1 || entity.x >= WIDTH || entity.y < 1 || entity.y >= HEIGHT;
}

void game_over() {
    clear();
    mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
    mvprintw(HEIGHT / 2 + 1, WIDTH / 2 - 5, "Final Score: %d", score);
    refresh();
    getch();
    endwin();
}