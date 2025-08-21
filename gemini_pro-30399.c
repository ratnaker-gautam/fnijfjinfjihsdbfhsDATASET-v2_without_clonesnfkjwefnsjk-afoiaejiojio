//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Map size
#define MAP_WIDTH 28
#define MAP_HEIGHT 31

// Pac-Man's position
int pac_x, pac_y;

// Ghost positions
int ghost_x[4], ghost_y[4];

// Map
char map[MAP_HEIGHT][MAP_WIDTH] = {
    "#############################",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#############################"
};

// Function to print the map
void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

// Function to move Pac-Man
void move_pac_man(int dx, int dy) {
    // Check if the move is valid
    if (map[pac_y + dy][pac_x + dx] != '#') {
        // Move Pac-Man
        pac_x += dx;
        pac_y += dy;
    }
}

// Function to move a ghost
void move_ghost(int ghost_num) {
    // Get a random direction
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;

    // Check if the move is valid
    if (map[ghost_y[ghost_num] + dy][ghost_x[ghost_num] + dx] != '#') {
        // Move the ghost
        ghost_x[ghost_num] += dx;
        ghost_y[ghost_num] += dy;
    }
}

// Function to check if Pac-Man has eaten all the dots
int check_win() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (map[i][j] == '.') {
                return 0;
            }
        }
    }
    return 1;
}

// Function to check if Pac-Man has been caught by a ghost
int check_lose() {
    for (int i = 0; i < 4; i++) {
        if (pac_x == ghost_x[i] && pac_y == ghost_y[i]) {
            return 1;
        }
    }
    return 0;
}

// Main game loop
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Set Pac-Man's initial position
    pac_x = 13;
    pac_y = 15;

    // Set the ghosts' initial positions
    for (int i = 0; i < 4; i++) {
        ghost_x[i] = rand() % MAP_WIDTH;
        ghost_y[i] = rand() % MAP_HEIGHT;
    }

    // Main game loop
    while (!check_win() && !check_lose()) {
        // Print the map
        print_map();

        // Get user input
        char input = getchar();

        // Move Pac-Man
        switch (input) {
            case 'w':
                move_pac_man(0, -1);
                break;
            case 'a':
                move_pac_man(-1, 0);
                break;
            case 's':
                move_pac_man(0, 1);
                break;
            case 'd':
                move_pac_man(1, 0);
                break;
        }

        // Move the ghosts
        for (int i = 0; i < 4; i++) {
            move_ghost(i);
        }

        // Check if Pac-Man has eaten all the dots
        if (check_win()) {
            printf("You win!\n");
        }

        // Check if Pac-Man has been caught by a ghost
        if (check_lose()) {
            printf("You lose!\n");
        }
    }

    return 0;
}