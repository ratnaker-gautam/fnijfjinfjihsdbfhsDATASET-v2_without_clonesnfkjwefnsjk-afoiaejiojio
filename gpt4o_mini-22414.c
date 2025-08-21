//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

char map[HEIGHT][WIDTH] = {
    "###################",
    "#.....#.....#.....#",
    "#.###.#.###.#.###.#",
    "#.#...........#...#",
    "#.###.#####.###.###",
    "#.......#...#.....#",
    "#####.###.#.###.###",
    "#.....#...#.......#",
    "###################"
};

int pacmanX = 1, pacmanY = 1;
int score = 0;

void initialize() {
    initscr(); // Start curses mode
    keypad(stdscr, TRUE); // Enable special keys input
    noecho(); // Don't echo pressed keys
    curs_set(0); // Hide cursor
}

void draw() {
    clear(); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacmanY && j == pacmanX) {
                printw("P"); // Draw Pac-Man
            } else {
                printw("%c", map[i][j]); // Draw the map
            }
        }
        printw("\n");
    }
    printw("Score: %d\n", score);
    refresh(); // Refresh the screen to show changes
}

void movePacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;

    if (map[newY][newX] != '#') {
        pacmanX = newX;
        pacmanY = newY;

        if (map[newY][newX] == '.') {
            score += 10; // Increase score for eating pellet
            map[newY][newX] = ' '; // Remove pellet from map
        }
    }
}

int main() {
    initialize();
    draw();

    while (1) {
        int ch = getch(); // Get user input

        // Move based on input direction
        switch (ch) {
            case KEY_UP:
                movePacman(0, -1);
                break;
            case KEY_DOWN:
                movePacman(0, 1);
                break;
            case KEY_LEFT:
                movePacman(-1, 0);
                break;
            case KEY_RIGHT:
                movePacman(1, 0);
                break;
            case 'q': // Quit
                endwin();
                exit(0);
        }

        draw(); // Redraw the game state
        usleep(100000); // Slow down the loop
    }

    endwin(); // End curses mode
    return 0;
}