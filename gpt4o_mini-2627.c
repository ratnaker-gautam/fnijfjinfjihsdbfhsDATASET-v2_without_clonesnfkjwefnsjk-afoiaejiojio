//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define DOT '.'

typedef struct {
    int x;
    int y;
} Entity;

void initialize_game();
void cleanup_game();
void display(Entity pacman, Entity ghost, int score);
void move_pacman(Entity *pacman, int direction);
void move_ghost(Entity *ghost, Entity pacman);
int check_collision(Entity pacman, Entity ghost);
int is_within_bounds(int x, int y);

int main() {
    Entity pacman = {1, 1}; 
    Entity ghost = {WIDTH - 2, HEIGHT - 2};
    int score = 0;
    int ch;

    initialize_game();

    while (1) {
        display(pacman, ghost, score);
        ch = getch();

        switch (ch) {
            case 'w': move_pacman(&pacman, 0); break; // Up
            case 's': move_pacman(&pacman, 1); break; // Down
            case 'a': move_pacman(&pacman, 2); break; // Left
            case 'd': move_pacman(&pacman, 3); break; // Right
            case 'q': cleanup_game(); exit(0); break; // Quit
        }

        move_ghost(&ghost, pacman);
        if (check_collision(pacman, ghost)) {
            printw("Game Over! Your score: %d\n", score);
            refresh();
            sleep(2);
            cleanup_game();
            exit(0);
        }

        usleep(200000);
    }

    cleanup_game();
    return 0;
}

void initialize_game() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
}

void cleanup_game() {
    endwin();
}

void display(Entity pacman, Entity ghost, int score) {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                mvaddch(y, x, PACMAN);
            } else if (x == ghost.x && y == ghost.y) {
                mvaddch(y, x, GHOST);
            } else {
                mvaddch(y, x, DOT);
            }
        }
    }
    mvprintw(HEIGHT + 1, 0, "Score: %d", score);
    refresh();
}

void move_pacman(Entity *pacman, int direction) {
    switch (direction) {
        case 0: pacman->y = (pacman->y > 0) ? pacman->y - 1 : pacman->y; break; // Up
        case 1: pacman->y = (pacman->y < HEIGHT - 1) ? pacman->y + 1 : pacman->y; break; // Down
        case 2: pacman->x = (pacman->x > 0) ? pacman->x - 1 : pacman->x; break; // Left
        case 3: pacman->x = (pacman->x < WIDTH - 1) ? pacman->x + 1 : pacman->x; break; // Right
    }
}

void move_ghost(Entity *ghost, Entity pacman) {
    if (ghost->x < pacman.x) ghost->x++;
    if (ghost->x > pacman.x) ghost->x--;
    if (ghost->y < pacman.y) ghost->y++;
    if (ghost->y > pacman.y) ghost->y--;
}

int check_collision(Entity pacman, Entity ghost) {
    return pacman.x == ghost.x && pacman.y == ghost.y;
}

int is_within_bounds(int x, int y) {
    return (x >= 0 && x < WIDTH) && (y >= 0 && y < HEIGHT);
}