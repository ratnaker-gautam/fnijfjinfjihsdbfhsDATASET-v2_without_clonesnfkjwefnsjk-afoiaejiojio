//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define FOOD_SYMBOL 'o'
#define PACMAN_SYMBOL 'P'
#define GHOST_SYMBOL 'G'

typedef struct {
    int x, y;
} Position;

Position pacman;
Position ghost;
int food_count = 5;
int food_eaten = 0;

void initialize_game() {
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;
    ghost.x = rand() % WIDTH;
    ghost.y = rand() % HEIGHT;
    
    initscr(); 
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100);
}

void draw() {
    clear();
    mvaddch(pacman.y, pacman.x, PACMAN_SYMBOL);
    mvaddch(ghost.y, ghost.x, GHOST_SYMBOL);
    
    for (int i = 0; i < food_count; ++i) {
        int food_x = rand() % WIDTH;
        int food_y = rand() % HEIGHT;
        mvaddch(food_y, food_x, FOOD_SYMBOL);
    }

    mvprintw(0, 0, "Food eaten: %d", food_eaten);
    refresh();
}

void move_pacman(int dx, int dy) {
    pacman.x += dx;
    pacman.y += dy;

    if (pacman.x < 0) pacman.x = 0;
    if (pacman.x >= WIDTH) pacman.x = WIDTH - 1;
    if (pacman.y < 1) pacman.y = 1; // Leave space for score display
    if (pacman.y >= HEIGHT) pacman.y = HEIGHT - 1;
}

void move_ghost() {
    // Simple ghost AI: moves towards Pac-Man
    if (pacman.x > ghost.x) ghost.x++;
    if (pacman.x < ghost.x) ghost.x--;
    if (pacman.y > ghost.y) ghost.y++;
    if (pacman.y < ghost.y) ghost.y--;
}

int check_collision() {
    if (pacman.x == ghost.x && pacman.y == ghost.y) {
        return 1; // Pac-Man caught by ghost
    }
    return 0;
}

int check_food_collision() {
    for (int i = 0; i < food_count; ++i) {
        int food_x = rand() % WIDTH;
        int food_y = rand() % HEIGHT;
        if (pacman.x == food_x && pacman.y == food_y) {
            food_eaten++;
            return 1; // Food eaten
        }
    }
    return 0;
}

void cleanup() {
    endwin();
}

int main() {
    srand(time(NULL));
    initialize_game();

    while (1) {
        draw();
        int ch = getch();

        switch (ch) {
            case KEY_UP: move_pacman(0, -1); break;
            case KEY_DOWN: move_pacman(0, 1); break;
            case KEY_LEFT: move_pacman(-1, 0); break;
            case KEY_RIGHT: move_pacman(1, 0); break;
            case 'q': cleanup(); return 0; // Quit
        }

        move_ghost();
        if (check_collision()) {
            mvprintw(HEIGHT, 0, "Game Over! You were caught!");
            refresh();
            sleep(2);
            break;
        }

        check_food_collision();
    }

    cleanup();
    return 0;
}