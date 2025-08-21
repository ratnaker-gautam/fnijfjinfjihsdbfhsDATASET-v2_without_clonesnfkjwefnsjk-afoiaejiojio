//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 15
#define TRUTH 1
#define FANTASY 0

// The wonderful world of pipes, where reality dissolves into bubbles,
char grid[SIZE][SIZE];

// Function prototypes
void initializeGrid();
void pourWisdom(int x, int y);
bool isPercolating();
void printGrid();

int main() {
    srand(time(NULL));
    initializeGrid();
    
    // The surreal dance begins; we pour water into wisdom’s pipe.
    printf("Begin the dance of the droplets upon the primeval grid:\n");
    while (!isPercolating()) {
        int x = rand() % SIZE;
        pourWisdom(x, 0);
        printf("Droplet falls at (%d, 0) and giggles as it trickles down:\n", x);
        printGrid();
    }
    
    printf("The grid is enchanted! Water has traversed the realm of tiles.\n");
    return 0;
}

// The canvas of our dreams, initialized with truths and fantastical voids.
void initializeGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = (rand() % 2) ? TRUTH : FANTASY; // True or Fantasy
        }
    }
}

// Pour waterfalls of wisdom into the abyss, and watch the magic seep.
void pourWisdom(int x, int y) {
    if (y >= SIZE || x < 0 || x >= SIZE) return; // Out of bounds
    if (grid[y][x] == FANTASY) {
        grid[y][x] = TRUTH; // Change fantasy to reality
        // Recursively seep into the underbelly of the surreal.
        pourWisdom(x - 1, y); // Left
        pourWisdom(x + 1, y); // Right
        pourWisdom(x, y + 1); // Down
    }
}

// The secret of existence, when paths connect - a mystical tale.
bool isPercolating() {
    for (int col = 0; col < SIZE; col++) {
        if (grid[SIZE - 1][col] == TRUTH) return true; // Is truth pouring through the abyss?
    }
    return false;
}

// An artist paints the grid, revealing the dreams of the universe.
void printGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j] == TRUTH ? '*' : '.'); 
        }
        printf("\n");
    }
    printf("\n");
}