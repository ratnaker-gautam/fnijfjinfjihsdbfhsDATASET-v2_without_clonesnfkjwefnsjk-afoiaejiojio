//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define SPACE ' '
#define DOT '.'
#define PACMAN 'C'
#define GHOST 'G'

typedef struct {
    int x, y;
} Position;

void initialize();
void draw();
void move_pacman(int dx, int dy);
void move_ghost();
int check_collision();
void cleanup();

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghost;

int main() {
    initialize();
    srand(time(NULL));

    while (1) {
        clear();
        draw();

        if (check_collision()) {
            mvprintw(12, 0, "Game Over! Press any key to exit.");
            refresh();
            getch();
            break;
        }

        int ch = getch();
        switch(ch) {
            case 'w': move_pacman(0, -1); break; // Up
            case 's': move_pacman(0, 1); break;  // Down
            case 'a': move_pacman(-1, 0); break; // Left
            case 'd': move_pacman(1, 0); break;  // Right
            case 'q': cleanup(); exit(0);         // Quit
        }

        move_ghost();
        usleep(150000); // Sleep for 150 ms
    }

    cleanup();
    return 0;
}

void initialize() {
    // Initialize screen
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    
    // Create game grid
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL; // Walls
            } else {
                grid[i][j] = DOT; // Dots to collect
            }
        }
    }

    grid[1][1] = SPACE; // Starting empty space
    pacman.x = 1;
    pacman.y = 1;

    grid[HEIGHT - 2][WIDTH - 2] = SPACE; // Ghost's starting point
    ghost.x = HEIGHT - 2;
    ghost.y = WIDTH - 2;
}

void draw() {
    // Draw the grid and characters
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.y && j == pacman.x) {
                mvprintw(i, j, "%c", PACMAN);
            } else if (i == ghost.y && j == ghost.x) {
                mvprintw(i, j, "%c", GHOST);
            } else {
                mvprintw(i, j, "%c", grid[i][j]);
            }
        }
    }
    refresh();
}

void move_pacman(int dx, int dy) {
    int new_x = pacman.x + dx;
    int new_y = pacman.y + dy;

    if (grid[new_y][new_x] != WALL) {
        if (grid[new_y][new_x] == DOT) {
            grid[new_y][new_x] = SPACE; // Collect the dot
        }
        pacman.x = new_x;
        pacman.y = new_y;
    }
}

void move_ghost() {
    // Simple movement of the ghost for reproducibility
    if (pacman.x < ghost.x) {
        ghost.x--; // Move left
    } else if (pacman.x > ghost.x) {
        ghost.x++; // Move right
    }

    if (pacman.y < ghost.y) {
        ghost.y--; // Move up
    } else if (pacman.y > ghost.y) {
        ghost.y++; // Move down
    }
}

int check_collision() {
    return (pacman.x == ghost.x && pacman.y == ghost.y);
}

void cleanup() {
    endwin();
}