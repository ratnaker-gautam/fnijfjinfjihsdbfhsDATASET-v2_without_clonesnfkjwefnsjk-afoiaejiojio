//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Linus Torvalds
// Pac-Man clone in the spirit of Linus Torvalds

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WIDTH  28
#define HEIGHT 36

#define WALL  '#'
#define EMPTY '.'
#define PACMAN 'O'
#define GHOST 'G'

#define UP    1
#define DOWN  2
#define LEFT  3
#define RIGHT 4

// Map of the maze
char map[HEIGHT][WIDTH] = {
    "###############################",
    "#...............#...............#",
    "#.##############.##############.#",
    "#.#..............#..............#.##",
    "#.#.#####.#####.#####.#####.#####.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#######.#######.#######.#######.#.#",
    "#.#.#.....#.....#.....#.....#.#.#.#.#",
    "#.##.#####.#####.#####.#####.#####.##.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.##.#####.#####.#####.#####.#####.##.#",
    "#.#.#.....#.....#.....#.....#.#.#.#.#",
    "#.#.#######.#######.#######.#######.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#.#",
    "#.##.#####.#####.#####.#####.#####.##.#",
    "#.#.#.....#.....#.....#.....#.#.#.#.#",
    "#.##############.##############.#",
    "#...............#...............#",
    "###############################",
};

// Current position of Pac-Man
int pacx, pacy, pacdir;

// Current position of ghosts
int ghostx[4], ghosty[4], ghostdir[4];

// Main game loop
void gameloop() {
    while (1) {
        // Clear the screen
        printf("\033[2J\033[H");

        // Draw the maze
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", map[y][x]);
            }
            printf("\n");
        }

        // Draw Pac-Man
        printf("\033[%d;%dH%c", pacy+1, pacx+1, PACMAN);

        // Draw ghosts
        for (int i = 0; i < 4; i++) {
            printf("\033[%d;%dH%c", ghosty[i]+1, ghostx[i]+1, GHOST);
        }

        // Get input from the user
        char input = getchar();

        // Update Pac-Man's position
        switch (input) {
            case 'w':
                pacdir = UP;
                break;
            case 's':
                pacdir = DOWN;
                break;
            case 'a':
                pacdir = LEFT;
                break;
            case 'd':
                pacdir = RIGHT;
                break;
        }

        // Move Pac-Man
        switch (pacdir) {
            case UP:
                pacy--;
                break;
            case DOWN:
                pacy++;
                break;
            case LEFT:
                pacx--;
                break;
            case RIGHT:
                pacx++;
                break;
        }

        // Wrap Pac-Man around the screen
        if (pacx < 0) pacx = WIDTH - 1;
        if (pacx >= WIDTH) pacx = 0;
        if (pacy < 0) pacy = HEIGHT - 1;
        if (pacy >= HEIGHT) pacy = 0;

        // Update ghosts' positions
        for (int i = 0; i < 4; i++) {
            // Choose a random direction for the ghost
            ghostdir[i] = rand() % 4 + 1;

            // Move the ghost
            switch (ghostdir[i]) {
                case UP:
                    ghosty[i]--;
                    break;
                case DOWN:
                    ghosty[i]++;
                    break;
                case LEFT:
                    ghostx[i]--;
                    break;
                case RIGHT:
                    ghostx[i]++;
                    break;
            }

            // Wrap the ghost around the screen
            if (ghostx[i] < 0) ghostx[i] = WIDTH - 1;
            if (ghostx[i] >= WIDTH) ghostx[i] = 0;
            if (ghosty[i] < 0) ghosty[i] = HEIGHT - 1;
            if (ghosty[i] >= HEIGHT) ghosty[i] = 0;

            // Check if Pac-Man has collided with a ghost
            if (pacx == ghostx[i] && pacy == ghosty[i]) {
                // Pac-Man has died
                printf("Pac-Man died!\n");
                exit(0);
            }
        }

        // Sleep for a bit
        usleep(100000);
    }
}

// Main function
int main() {
    // Initialize the game
    pacx = WIDTH / 2;
    pacy = HEIGHT / 2;
    pacdir = UP;

    for (int i = 0; i < 4; i++) {
        ghostx[i] = rand() % WIDTH;
        ghosty[i] = rand() % HEIGHT;
        ghostdir[i] = rand() % 4 + 1;
    }

    // Start the game loop
    gameloop();

    return 0;
}