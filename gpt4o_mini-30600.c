//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define WALL '#'
#define EMPTY ' '

typedef struct {
    int x, y;
} Entity;

char map[HEIGHT][WIDTH] = {
    "####################",
    "#  P              #",
    "#                G#",
    "#                  #",
    "#   ######        #",
    "#   #            #",
    "#                #",
    "#   G            #",
    "####################",
};

Entity pacman;
Entity ghost;

void initialize() {
    initscr();              // Start curses mode
    noecho();               // Don't echo pressed keys
    cbreak();              // Disable line buffering
    keypad(stdscr, TRUE);  // Enable function keys
    curs_set(0);           // Hide the cursor

    pacman.x = 1;          // Initial position of Pac-Man
    pacman.y = 1;

    ghost.x = 17;          // Initial position of Ghost
    ghost.y = 2;
}

void draw() {
    clear();               // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.y && j == pacman.x) {
                mvaddch(i, j, PACMAN);
            } else if (i == ghost.y && j == ghost.x) {
                mvaddch(i, j, GHOST);
            } else {
                mvaddch(i, j, map[i][j]);
            }
        }
    }
    refresh();            // Refresh the screen
}

void move_entity(Entity *entity, int dx, int dy) {
    int new_x = entity->x + dx;
    int new_y = entity->y + dy;

    // Check for wall collisions
    if (map[new_y][new_x] != WALL) {
        entity->x = new_x;
        entity->y = new_y;
    }
}

void game_loop() {
    int ch;
    while (1) {
        draw();
        
        ch = getch(); // Get user input

        // Controls for Pac-Man
        if (ch == KEY_UP) {
            move_entity(&pacman, 0, -1);
        } else if (ch == KEY_DOWN) {
            move_entity(&pacman, 0, 1);
        } else if (ch == KEY_LEFT) {
            move_entity(&pacman, -1, 0);
        } else if (ch == KEY_RIGHT) {
            move_entity(&pacman, 1, 0);
        } else if (ch == 'q') {
            break; // Exit if 'q' is pressed
        }
        
        // Simple ghost AI - Move towards Pac-Man
        if (ghost.x < pacman.x) {
            move_entity(&ghost, 1, 0);
        } else if (ghost.x > pacman.x) {
            move_entity(&ghost, -1, 0);
        }
        if (ghost.y < pacman.y) {
            move_entity(&ghost, 0, 1);
        } else if (ghost.y > pacman.y) {
            move_entity(&ghost, 0, -1);
        }

        // Check for game over
        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
            refresh();
            sleep(2);
            break;
        }
    }
}

void cleanup() {
    endwin(); // End curses mode
}

int main() {
    initialize();
    game_loop();
    cleanup();
    return 0;
}