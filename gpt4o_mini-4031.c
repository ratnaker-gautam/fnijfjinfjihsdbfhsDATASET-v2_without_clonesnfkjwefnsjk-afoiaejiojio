//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: retro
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
#define FOOD '.'
#define EMPTY ' '

char maze[HEIGHT][WIDTH] = {
    "##################",
    "#......#........#",
    "#.####.#.######.#",
    "#.#  #.#......#.#",
    "#.#  ####.####.#.#",
    "#......#......#.#",
    "#####.#########.#",
    "#......#.......#",
    "#################",
};

int pacman_x = 1, pacman_y = 1;
int ghost_x = 1, ghost_y = 8;

void draw() {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman_x && y == pacman_y) {
                mvaddch(y, x, PACMAN);
            } else if (x == ghost_x && y == ghost_y) {
                mvaddch(y, x, GHOST);
            } else {
                mvaddch(y, x, maze[y][x]);
            }
        }
    }
    refresh();
}

int is_move_valid(int x, int y) {
    return maze[y][x] != WALL;
}

void move_ghost() {
    // Simple ghost movement logic: move towards Pac-Man
    if (ghost_x < pacman_x && is_move_valid(ghost_x + 1, ghost_y)) {
        ghost_x++;
    } else if (ghost_x > pacman_x && is_move_valid(ghost_x - 1, ghost_y)) {
        ghost_x--;
    } else if (ghost_y < pacman_y && is_move_valid(ghost_x, ghost_y + 1)) {
        ghost_y++;
    } else if (ghost_y > pacman_y && is_move_valid(ghost_x, ghost_y - 1)) {
        ghost_y--;
    }
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(100); // Non-blocking input

    while (1) {
        draw();
        int ch = getch();

        switch (ch) {
            case KEY_UP:
                if (is_move_valid(pacman_x, pacman_y - 1)) {
                    pacman_y--;
                }
                break;
            case KEY_DOWN:
                if (is_move_valid(pacman_x, pacman_y + 1)) {
                    pacman_y++;
                }
                break;
            case KEY_LEFT:
                if (is_move_valid(pacman_x - 1, pacman_y)) {
                    pacman_x--;
                }
                break;
            case KEY_RIGHT:
                if (is_move_valid(pacman_x + 1, pacman_y)) {
                    pacman_x++;
                }
                break;
            case 'q': // Quit
                endwin();
                return 0;
        }

        move_ghost();

        if (pacman_x == ghost_x && pacman_y == ghost_y) {
            clear();
            mvprintw(HEIGHT / 2, (WIDTH - 13) / 2, "Game Over!");
            refresh();
            sleep(2);
            break;
        }
    }

    endwin();
    return 0;
}