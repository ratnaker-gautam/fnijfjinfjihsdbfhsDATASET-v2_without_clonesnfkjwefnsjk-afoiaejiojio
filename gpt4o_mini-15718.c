//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_GHOSTS 2

typedef struct {
    int x;
    int y;
} position;

char maze[HEIGHT][WIDTH + 1] = {
    "###################",
    "#........#........#",
    "#.#######.#######.#",
    "#........#........#",
    "#######.###.#######",
    "#.....#.#.#.#.....#",
    "#####.#.#.#.#####.#",
    "#........#........#",
    "###################",
};

position pacman;
position ghosts[NUM_GHOSTS];

void init_game() {
    pacman.x = 1;
    pacman.y = 1;

    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].x = 3 + i * 2;
        ghosts[i].y = 1;
    }
}

void draw_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i, 0, maze[i]);
    }
}

void draw_pacman() {
    mvaddch(pacman.y, pacman.x, 'C');
}

void draw_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        mvaddch(ghosts[i].y, ghosts[i].x, 'G');
    }
}

int can_move(int x, int y) {
    return maze[y][x] != '#';
}

void move_pacman(int dx, int dy) {
    if (can_move(pacman.x + dx, pacman.y + dy)) {
        pacman.x += dx;
        pacman.y += dy;
    }
}

void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        int direction = rand() % 4; // Random movement for ghost
        switch (direction) {
            case 0: // Move up
                if (can_move(ghosts[i].x, ghosts[i].y - 1)) {
                    ghosts[i].y--;
                }
                break;
            case 1: // Move down
                if (can_move(ghosts[i].x, ghosts[i].y + 1)) {
                    ghosts[i].y++;
                }
                break;
            case 2: // Move left
                if (can_move(ghosts[i].x - 1, ghosts[i].y)) {
                    ghosts[i].x--;
                }
                break;
            case 3: // Move right
                if (can_move(ghosts[i].x + 1, ghosts[i].y)) {
                    ghosts[i].x++;
                }
                break;
        }
    }
}

void check_collision() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
            printw("\nGame Over! You were caught by a ghost!\n");
            endwin();
            exit(0);
        }
    }
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    init_game();

    while (1) {
        clear();
        draw_maze();
        draw_pacman();
        draw_ghosts();
        refresh();

        int ch = getch();
        switch (ch) {
            case KEY_UP:
                move_pacman(0, -1);
                break;
            case KEY_DOWN:
                move_pacman(0, 1);
                break;
            case KEY_LEFT:
                move_pacman(-1, 0);
                break;
            case KEY_RIGHT:
                move_pacman(1, 0);
                break;
        }

        move_ghosts();
        check_collision();
        usleep(200000); // Sleep for 200 milliseconds
    }

    endwin();
    return 0;
}