//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRIDSIZE 10 // Size of the grid
#define OPEN 'O'    // Represents an open site
#define BLOCKED 'X' // Represents a blocked site

// Structure to represent the percolation grid
typedef struct {
    char grid[GRIDSIZE][GRIDSIZE];
    int openedCount;
} PercolationGrid;

void initializeGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRIDSIZE; i++) {
        for (int j = 0; j < GRIDSIZE; j++) {
            pg->grid[i][j] = BLOCKED; // Start with all sites blocked
        }
    }
    pg->openedCount = 0; // No opened sites at the beginning
}

void printGrid(const PercolationGrid *pg) {
    printf("\nCurrent Grid State:\n");
    for (int i = 0; i < GRIDSIZE; i++) {
        for (int j = 0; j < GRIDSIZE; j++) {
            printf("%c ", pg->grid[i][j]);
        }
        printf("\n");
    }
}

void openSite(PercolationGrid *pg, int row, int col) {
    if (row < 0 || row >= GRIDSIZE || col < 0 || col >= GRIDSIZE) {
        printf("Oops! Out of bounds! Please choose a valid site.\n");
        return;
    }

    if (pg->grid[row][col] == OPEN) {
        printf("This site is already open!\n");
        return; // Already open
    }
    
    pg->grid[row][col] = OPEN; // Open the site
    pg->openedCount++;
    printf("Hooray! Opened site (%d, %d)! Total opened sites: %d\n", row, col, pg->openedCount);
}

int checkPercolation(const PercolationGrid *pg) {
    for (int col = 0; col < GRIDSIZE; col++) {
        if (pg->grid[0][col] == OPEN && pg->grid[GRIDSIZE-1][col] == OPEN) {
            printf("Wow! The system percolates through column %d!\n", col);
            return 1; // Percolates
        }
    }
    printf("Oh no! The system does NOT percolate yet. Keep opening sites!\n");
    return 0; // Does not percolate
}

int main() {
    PercolationGrid percolationGrid;

    initializeGrid(&percolationGrid);
    printGrid(&percolationGrid);
    srand(time(NULL)); // Seed random number generator

    char command;
    int row, col;

    printf("Welcome to the Cheerful Percolation Simulator!\n");
    printf("Commands: \n");
    printf("  'o' to open a site (followed by row and column)\n");
    printf("  'q' to quit\n");

    while (1) {
        printf("Please enter a command: ");
        scanf(" %c", &command);

        if (command == 'o') {
            printf("Enter row and column (0 to %d): ", GRIDSIZE - 1);
            scanf("%d %d", &row, &col);
            openSite(&percolationGrid, row, col);
            printGrid(&percolationGrid);
            if (checkPercolation(&percolationGrid)) {
                printf("Hooray! The system PERCOLATES! 🎉\n");
                break; // Exit if the system percolates
            }
        } else if (command == 'q') {
            printf("Thanks for playing! Bye! 👋\n");
            break; // Exit the game
        } else {
            printf("Invalid command! Please try again 😊.\n");
        }
    }

    return 0;
}