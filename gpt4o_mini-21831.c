//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PACMAN 'O'
#define GHOST 'G'
#define DOT '.'
#define EMPTY ' '

typedef struct {
    int x, y;
} Entity;

Entity pacman;
Entity ghost;
char map[HEIGHT][WIDTH];

void initialize_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = WALL;
            } else {
                map[i][j] = (rand() % 5 == 0) ? DOT : EMPTY;
            }
        }
    }
    pacman.x = 1; pacman.y = 1; map[pacman.y][pacman.x] = PACMAN;
    ghost.x = WIDTH - 2; ghost.y = HEIGHT - 2; map[ghost.y][ghost.x] = GHOST;
}

void draw_map() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, map[i][j]);
        }
    }
    refresh();
}

void move_pacman(int dx, int dy) {
    int new_x = pacman.x + dx;
    int new_y = pacman.y + dy;
    if (map[new_y][new_x] != WALL) {
        if (map[new_y][new_x] == DOT) {
            // Consume dot
            map[new_y][new_x] = EMPTY;
        }
        map[pacman.y][pacman.x] = EMPTY; // Clear old position
        pacman.x = new_x; pacman.y = new_y;
        map[pacman.y][pacman.x] = PACMAN; // Set new position
    }
}

void move_ghost() {
    // Simple Ghost A.I. that follows pacman
    int dx = pacman.x - ghost.x;
    int dy = pacman.y - ghost.y;

    if (abs(dx) > abs(dy)) {
        ghost.x += (dx > 0) ? 1 : -1;
    } else {
        ghost.y += (dy > 0) ? 1 : -1;
    }

    if (map[ghost.y][ghost.x] == WALL) {
        ghost.x -= (dx > 0) ? 1 : -1; // Undo move against wall
        ghost.y -= (dy > 0) ? 1 : -1; // Undo move against wall
    }
    map[ghost.y][ghost.x] = GHOST; // Update ghost position
}

int main() {
    initscr();              // Start ncurses mode
    noecho();               // Don't echo input
    cbreak();              // Disable line buffering
    keypad(stdscr, TRUE);   // Enable special keys
    curs_set(0);           // Hide the cursor
    srand(time(NULL));      // Seed random number generator

    initialize_map();
    char ch;

    while (1) {
        draw_map();
        ch = getch();

        switch (ch) {
            case 'w': move_pacman(0, -1); break;
            case 's': move_pacman(0, 1); break;
            case 'a': move_pacman(-1, 0); break;
            case 'd': move_pacman(1, 0); break;
            case 'q': endwin(); exit(0); break;
        }
        
        move_ghost();
        
        // Check for game over condition
        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            draw_map();
            mvprintw(HEIGHT / 2, (WIDTH / 2) - 5, "GAME OVER!");
            refresh();
            sleep(2);
            break;
        }
        usleep(200000); // Control speed of the game
    }

    endwin(); // End ncurses mode
    return 0;
}