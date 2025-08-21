//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: calm
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN '@'
#define GHOST 'G'
#define WALL '#'
#define EMPTY ' '
#define FOOD '.'

typedef struct {
    int x;
    int y;
} Position;

char map[HEIGHT][WIDTH] = {
    "####################",
    "#........#.........#",
    "#.######.#.#######.#",
    "#.######.#.#######.#",
    "#..................#",
    "####################",
    "####################",
    "#.........#........#",
    "#.######.#.#######.#",
    "#..................#",
    "####################",
};

Position pacman;
Position ghost;

void initialize() {
    initscr();            // Start ncurses mode
    noecho();             // Don't echo pressed keys
    cbreak();             // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys capturing
    curs_set(0);          // Hide the cursor
}

void cleanup() {
    endwin(); // End ncurses mode
}

void draw() {
    clear(); // Clear the window
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.y && j == pacman.x) {
                addch(PACMAN);
            } else if (i == ghost.y && j == ghost.x) {
                addch(GHOST);
            } else {
                addch(map[i][j]);
            }
        }
    }
    refresh(); // Refresh the screen
}

void move_pacman(int ch) {
    int new_x = pacman.x;
    int new_y = pacman.y;

    if (ch == KEY_UP) new_y--;
    else if (ch == KEY_DOWN) new_y++;
    else if (ch == KEY_LEFT) new_x--;
    else if (ch == KEY_RIGHT) new_x++;

    if (map[new_y][new_x] != WALL) {
        pacman.x = new_x;
        pacman.y = new_y;

        if (map[new_y][new_x] == FOOD) {
            map[new_y][new_x] = EMPTY; // Pac-man eats food
        }
    }
}

void move_ghost() {
    int direction = rand() % 4; // Random direction for the ghost
    int new_x = ghost.x;
    int new_y = ghost.y;

    if (direction == 0) new_y--; // Up
    else if (direction == 1) new_y++; // Down
    else if (direction == 2) new_x--; // Left
    else if (direction == 3) new_x++; // Right

    if (map[new_y][new_x] != WALL) {
        ghost.x = new_x;
        ghost.y = new_y;
    }
}

int main() {
    pacman.x = 1;
    pacman.y = 1;
    ghost.x = 15;
    ghost.y = 5;

    initialize();
    while (1) {
        draw();
        int ch = getch(); // Get user input
        if (ch == 'q') break; // Quit on 'q'
        move_pacman(ch);
        move_ghost();
        usleep(100000); // Small delay for game pace
    }
    cleanup();
    return 0;
}