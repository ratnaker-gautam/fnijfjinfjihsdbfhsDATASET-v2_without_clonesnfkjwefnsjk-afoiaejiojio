//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: active
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2

char maze[HEIGHT][WIDTH] = {
    "####################",
    "#............#.....#",
    "#.####.#####.#.###.#",
    "#......#.....#.....#",
    "######.#.#####.#####",
    "#......#...........#",
    "#.#.####.###.#.###.#",
    "#.#........#.#.....#",
    "#.#####.#####.###.#.",
    "####################"
};

typedef struct {
    int x, y;
} Pacman;

typedef struct {
    int x, y;
} Ghost;

void draw_maze(Pacman pacman, Ghost ghosts[]) {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printw("P");
            } else {
                int ghost_found = 0;
                for (int g = 0; g < GHOST_COUNT; g++) {
                    if (x == ghosts[g].x && y == ghosts[g].y) {
                        printw("G");
                        ghost_found = 1;
                        break;
                    }
                }
                if (!ghost_found) {
                    printw("%c", maze[y][x]);
                }
            }
        }
        printw("\n");
    }
}

int can_move(int x, int y) {
    return maze[y][x] != '#'; // check for wall
}

void move_ghosts(Ghost ghosts[]) {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int direction = rand() % 4; // Random direction
        int new_x = ghosts[i].x, new_y = ghosts[i].y;

        switch (direction) {
            case 0: new_x = ghosts[i].x - 1; break; // left
            case 1: new_x = ghosts[i].x + 1; break; // right
            case 2: new_y = ghosts[i].y - 1; break; // up
            case 3: new_y = ghosts[i].y + 1; break; // down
        }

        if (can_move(new_x, new_y)) {
            ghosts[i].x = new_x;
            ghosts[i].y = new_y;
        }
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    srand(time(NULL));

    Pacman pacman = {1, 1};
    Ghost ghosts[GHOST_COUNT] = {{5, 5}, {8, 3}};

    while (1) {
        draw_maze(pacman, ghosts);
        move_ghosts(ghosts);

        int ch = getch();
        switch (ch) {
            case KEY_UP:
                if (can_move(pacman.x, pacman.y - 1)) pacman.y--;
                break;
            case KEY_DOWN:
                if (can_move(pacman.x, pacman.y + 1)) pacman.y++;
                break;
            case KEY_LEFT:
                if (can_move(pacman.x - 1, pacman.y)) pacman.x--;
                break;
            case KEY_RIGHT:
                if (can_move(pacman.x + 1, pacman.y)) pacman.x++;
                break;
            case 'q':
                endwin();
                return 0;
        }

        // Check for collision with ghosts
        for (int g = 0; g < GHOST_COUNT; g++) {
            if (pacman.x == ghosts[g].x && pacman.y == ghosts[g].y) {
                clear();
                printw("Game Over! You were caught by a ghost.\n");
                refresh();
                sleep(2);
                endwin();
                return 0;
            }
        }

        usleep(100000); // To slow down the game loop
    }

    endwin();
    return 0;
}