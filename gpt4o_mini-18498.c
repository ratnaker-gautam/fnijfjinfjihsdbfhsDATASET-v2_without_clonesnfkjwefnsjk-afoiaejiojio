//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define DOT '.'
#define WALL '#'

char maze[HEIGHT][WIDTH] = {
    "###################",
    "#.................#",
    "#.#####.###########",
    "#.......#.........#",
    "#.#############.#.#",
    "#...............#.#",
    "#######.###.###..#.", 
    "#.....#......#...#",
    "###################"
};

int pacman_x = 1, pacman_y = 1;
int score = 0;

void init() {
    initscr();            // Start ncurses mode
    noecho();             // Don't echo pressed keys
    cbreak();             // Disable line buffering
    keypad(stdscr, TRUE); // Enable arrow keys and other function keys
    curs_set(0);          // Hide the cursor
}

void draw() {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman_x && y == pacman_y) {
                mvaddch(y, x, PACMAN);
            } else {
                mvaddch(y, x, maze[y][x]);
            }
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", score);
    refresh();
}

int can_move(int new_x, int new_y) {
    return maze[new_y][new_x] != WALL;
}

void move_pacman(int new_x, int new_y) {
    if (can_move(new_x, new_y)) {
        if (maze[new_y][new_x] == DOT) {
            score++;
        }
        pacman_x = new_x;
        pacman_y = new_y;
        maze[new_y][new_x] = ' '; // Remove dot after collecting
    }
}

int main() {
    init();
    draw();

    while (1) {
        int ch = getch();
        
        switch (ch) {
            case KEY_UP: 
                move_pacman(pacman_x, pacman_y - 1);
                break;
            case KEY_DOWN: 
                move_pacman(pacman_x, pacman_y + 1);
                break;
            case KEY_LEFT: 
                move_pacman(pacman_x - 1, pacman_y);
                break;
            case KEY_RIGHT: 
                move_pacman(pacman_x + 1, pacman_y);
                break;
            case 'q': 
                endwin(); 
                return 0; // Quit the game
        }
        
        draw();
        usleep(100000); // Sleep for 100 ms for smooth movement
    }

    endwin();
    return 0;
}