//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: invasive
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

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL; // Creating walls around the grid
            } else {
                grid[i][j] = FOOD; // Filling with food
            }
        }
    }
    pacman_x = 1; // Initial position of Pac-Man
    pacman_y = 1;
    grid[pacman_y][pacman_x] = PACMAN;
}

void draw_grid() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, grid[i][j]); // Draw each character on the screen
        }
    }
    refresh();
}

void move_pacman(int dy, int dx) {
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;

    if (grid[new_y][new_x] != WALL) { // Check for walls
        grid[pacman_y][pacman_x] = FOOD; // Clear previous position
        pacman_x = new_x;
        pacman_y = new_y;
        grid[pacman_y][pacman_x] = PACMAN; // Set new position
    }
}

void place_ghost() {
    int ghost_x = rand() % (WIDTH - 2) + 1;
    int ghost_y = rand() % (HEIGHT - 2) + 1;
    grid[ghost_y][ghost_x] = GHOST; // Place ghost in available space
}

void move_ghost() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == GHOST) {
                int dir = rand() % 4;
                int new_x = j, new_y = i;

                if (dir == 0) new_y--; // Move up
                else if (dir == 1) new_y++; // Move down
                else if (dir == 2) new_x--; // Move left
                else if (dir == 3) new_x++; // Move right

                if (grid[new_y][new_x] != WALL && grid[new_y][new_x] != PACMAN) {
                    grid[i][j] = FOOD; // Clear the previous ghost position
                    grid[new_y][new_x] = GHOST; // Update to new position
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    initscr(); // Start curses mode
    cbreak(); // Disable line buffering
    noecho(); // Do not echo keyboard input
    keypad(stdscr, TRUE); // Enable arrow keys
    curs_set(0); // Hide the cursor

    initialize_grid();
    place_ghost();

    while (1) {
        draw_grid();
        int ch = getch(); // Get user input

        switch (ch) {
            case KEY_UP: move_pacman(-1, 0); break;
            case KEY_DOWN: move_pacman(1, 0); break;
            case KEY_LEFT: move_pacman(0, -1); break;
            case KEY_RIGHT: move_pacman(0, 1); break;
            case 'q': endwin(); exit(0); // Quit on 'q'
        }

        move_ghost(); // Move ghost after player move
        usleep(100000); // Sleep to slow down the game loop
    }

    endwin(); // End curses mode
    return 0;
}