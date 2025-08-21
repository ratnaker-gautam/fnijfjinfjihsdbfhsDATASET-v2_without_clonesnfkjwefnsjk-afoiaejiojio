//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'O'
#define GHOST 'G'
#define WALL '#'
#define EMPTY ' '

char map[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x, ghost_y;
int score = 0;

void initMap() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = WALL;
            } else {
                map[i][j] = EMPTY;
            }
        }
    }
    // Starting positions
    pacman_x = 1;
    pacman_y = 1;
    ghost_x = HEIGHT - 2;
    ghost_y = WIDTH - 2;
}

// Function to display the current map
void displayMap() {
    clear();
    map[pacman_y][pacman_x] = PACMAN;
    map[ghost_y][ghost_x] = GHOST;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, map[i][j]);
        }
    }
    mvprintw(HEIGHT + 1, 0, "Score: %d", score);
    refresh();
}

// Function to move the ghost randomly
void moveGhost() {
    int direction = rand() % 4; // 0: Up, 1: Down, 2: Left, 3: Right
    map[ghost_y][ghost_x] = EMPTY;

    if (direction == 0 && ghost_y > 1) {
        ghost_y--;
    } else if (direction == 1 && ghost_y < HEIGHT - 2) {
        ghost_y++;
    } else if (direction == 2 && ghost_x > 1) {
        ghost_x--;
    } else if (direction == 3 && ghost_x < WIDTH - 2) {
        ghost_x++;
    }
}

// Function to check for collision
int checkCollision() {
    return pacman_x == ghost_x && pacman_y == ghost_y;
}

int main() {
    srand(time(NULL));
    initscr(); // Start ncurses mode
    noecho(); // Disable echoing of pressed keys
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable keyboard mappings

    initMap();
    
    // Game loop
    while (1) {
        displayMap();
        
        // Move the ghost
        moveGhost();

        // Check for collision
        if (checkCollision()) {
            mvprintw(HEIGHT + 3, 0, "Game Over! Final Score: %d", score);
            refresh();
            break;
        }

        int ch = getch();
        switch (ch) {
            case 'w': if (pacman_y > 1) pacman_y--; break; // Up
            case 's': if (pacman_y < HEIGHT - 2) pacman_y++; break; // Down
            case 'a': if (pacman_x > 1) pacman_x--; break; // Left
            case 'd': if (pacman_x < WIDTH - 2) pacman_x++; break; // Right
            case 'q': goto end_game; // Exit 
        }

        usleep(200000); // Sleep to slow down the game
    }

end_game:
    endwin(); // End ncurses mode
    return 0;
}