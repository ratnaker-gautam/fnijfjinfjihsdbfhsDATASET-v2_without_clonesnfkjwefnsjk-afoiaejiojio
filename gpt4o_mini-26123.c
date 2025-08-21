//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'O'
#define WALL '#'
#define EMPTY ' '

typedef struct {
    int x;
    int y;
} Position;

void initializeGame(char grid[HEIGHT][WIDTH], Position *pacman) {
    // Initialize Grid with walls and empty spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL;
            } else {
                grid[i][j] = EMPTY;
            }
        }
    }
    // Set Pac-Man's starting position
    pacman->x = 1;
    pacman->y = 1;
    grid[pacman->y][pacman->x] = PACMAN;
}

void drawGrid(char grid[HEIGHT][WIDTH]) {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, grid[i][j]);
        }
    }
    refresh();
}

void updatePacmanPosition(char grid[HEIGHT][WIDTH], Position *pacman, int newX, int newY) {
    if (grid[newY][newX] != WALL) {
        grid[pacman->y][pacman->x] = EMPTY; // Clear the old position
        pacman->x = newX;
        pacman->y = newY;
        grid[newY][newX] = PACMAN; // Set the new position
    }
}

int main() {
    char grid[HEIGHT][WIDTH];
    Position pacman;

    // Initialize ncurses
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(FALSE);

    initializeGame(grid, &pacman);
    
    int ch;

    do {
        drawGrid(grid);
        ch = getch();

        switch (ch) {
            case KEY_UP:
                updatePacmanPosition(grid, &pacman, pacman.x, pacman.y - 1);
                break;
            case KEY_DOWN:
                updatePacmanPosition(grid, &pacman, pacman.x, pacman.y + 1);
                break;
            case KEY_LEFT:
                updatePacmanPosition(grid, &pacman, pacman.x - 1, pacman.y);
                break;
            case KEY_RIGHT:
                updatePacmanPosition(grid, &pacman, pacman.x + 1, pacman.y);
                break;
        }

        usleep(100000); // Sleep for 100ms to slow down the game loop
    } while (ch != 'q'); // Quit the game when 'q' is pressed

    endwin(); // End ncurses mode
    return 0;
}