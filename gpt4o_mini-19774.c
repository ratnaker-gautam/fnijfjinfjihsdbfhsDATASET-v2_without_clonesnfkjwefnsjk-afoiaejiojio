//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define WALL '#'
#define DOT '.'

char map[HEIGHT][WIDTH] = {
    "###################",
    "#.................#",
    "#.#####.#########.#",
    "#.#.....#.......#.#",
    "#.#####.#########.#",
    "#.................#",
    "#####.#############",
    "#.................#",
    "###################",
};

int pacman_x, pacman_y;
int ghost_x, ghost_y;
int score = 0;

void initialize_game() {
    pacman_x = 1;
    pacman_y = 1;
    ghost_x = WIDTH - 2;
    ghost_y = HEIGHT - 2;
}

void draw_map() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman_y && j == pacman_x) {
                mvaddch(i, j, PACMAN);
            } else if (i == ghost_y && j == ghost_x) {
                mvaddch(i, j, GHOST);
            } else {
                mvaddch(i, j, map[i][j]);
            }
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", score);
    refresh();
}

int can_move(int x, int y) {
    return map[y][x] != WALL;
}

void move_pacman(int dx, int dy) {
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;

    if (can_move(new_x, new_y)) {
        if (map[new_y][new_x] == DOT) {
            score++;
        }
        pacman_x = new_x;
        pacman_y = new_y;
    }
}

void move_ghost() {
    // Simple ghost movement logic (randomly moves)
    int direction = rand() % 4;
    int dx = 0, dy = 0;

    if (direction == 0) dy = -1; // up
    else if (direction == 1) dy = 1; // down
    else if (direction == 2) dx = -1; // left
    else if (direction == 3) dx = 1; // right

    int new_x = ghost_x + dx;
    int new_y = ghost_y + dy;

    if (can_move(new_x, new_y)) {
        ghost_x = new_x;
        ghost_y = new_y;
    }
}

int main() {
    srand(time(NULL));
    initscr(); // Initialize ncurses
    noecho(); // Don't echo pressed keys
    keypad(stdscr, TRUE); // Enable special keys
    curs_set(0); // Hide the cursor

    initialize_game();

    while (1) {
        draw_map();
        int ch = getch();

        switch (ch) {
            case 'w': move_pacman(0, -1); break; // Up
            case 's': move_pacman(0, 1); break; // Down
            case 'a': move_pacman(-1, 0); break; // Left
            case 'd': move_pacman(1, 0); break; // Right
            case 'q': endwin(); exit(0); // Quit
        }

        move_ghost();
        usleep(100000); // Sleep for a while to control speed
    }

    endwin(); // end ncurses mode
    return 0;
}