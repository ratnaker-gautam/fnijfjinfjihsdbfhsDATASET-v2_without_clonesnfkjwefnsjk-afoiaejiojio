//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: lively
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST 'G'
#define PACMAN 'P'
#define DOT '.'
#define WALL '#'

typedef struct {
    int x;
    int y;
} Position;

char game_map[HEIGHT][WIDTH] = {
    "####################",
    "#......#..........#",
    "#.####.#.#######..#",
    "#...............#.#",
    "#.######.#######..#",
    "#..........#.....#.",
    "####################",
};

Position pacman;
Position ghost;

void init_game() {
    pacman.x = 1;
    pacman.y = 1;
    ghost.x = 8;
    ghost.y = 5;
}

void draw_game() {
    clear();
    for (int h = 0; h < HEIGHT; h++) {
        for (int w = 0; w < WIDTH; w++) {
            if (h == pacman.y && w == pacman.x) {
                mvaddch(h, w, PACMAN);
            } else if (h == ghost.y && w == ghost.x) {
                mvaddch(h, w, GHOST);
            } else {
                mvaddch(h, w, game_map[h][w]);
            }
        }
    }
    refresh();
}

void move_pacman(int dx, int dy) {
    int new_x = pacman.x + dx;
    int new_y = pacman.y + dy;

    if (game_map[new_y][new_x] != WALL) {
        pacman.x = new_x;
        pacman.y = new_y;
    }
}

void move_ghost() {
    if (pacman.x < ghost.x) {
        ghost.x--;
    } else if (pacman.x > ghost.x) {
        ghost.x++;
    }

    if (pacman.y < ghost.y) {
        ghost.y--;
    } else if (pacman.y > ghost.y) {
        ghost.y++;
    }
}

void check_collision() {
    if (pacman.x == ghost.x && pacman.y == ghost.y) {
        mvprintw(HEIGHT, 0, "Game Over! Press any key to exit...");
        refresh();
        getch();
        exit(0);
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    nodelay(stdscr, TRUE);

    init_game();

    while (1) {
        draw_game();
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
            case 'q':
                endwin();
                return 0;
        }

        move_ghost();
        check_collision();

        usleep(100000); // Add some delay
    }

    endwin(); // Clean up ncurses
    return 0;
}