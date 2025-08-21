//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 20
#define OPENED 1
#define BLOCKED 0

// Structure to hold the state of the percolation system
typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    bool connected[GRID_SIZE][GRID_SIZE];
} Percolation;

// Function prototypes
void initialize_grid(Percolation *perc);
void display_grid(Percolation *perc);
void open_site(Percolation *perc, int x, int y);
bool is_open(Percolation *perc, int x, int y);
void check_connection(Percolation *perc);
bool percolates(Percolation *perc);
void simulate_percolation(Percolation *perc);

int main() {
    srand(time(NULL)); // Seed for random number generation
    Percolation perc;
    initialize_grid(&perc);
    
    printf("Welcome to the Percolation Simulator!\n");
    
    // Simulate the opening of sites
    while (1) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        printf("Attempting to open site (%d, %d)...\n", x, y);
        open_site(&perc, x, y);
        display_grid(&perc);
        
        // Check if the grid percolates
        check_connection(&perc);
        if (percolates(&perc)) {
            printf("The system percolates!\n");
            break;
        }
        
        // Wait for a moment to simulate time passing
        usleep(500000); // Half a second
    }

    printf("Thanks for playing!\n");
    return 0;
}

// Initializes the grid with blocked sites
void initialize_grid(Percolation *perc) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            perc->grid[i][j] = BLOCKED;
            perc->connected[i][j] = false; // No site is connected initially
        }
    }
}

// Function to display the current state of the grid
void display_grid(Percolation *perc) {
    printf("\nCurrent grid state:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", perc->grid[i][j]);
        }
        printf("\n");
    }
}

// Function to open a specific site
void open_site(Percolation *perc, int x, int y) {
    if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
        perc->grid[x][y] = OPENED;
        printf("Opened site (%d, %d)!\n", x, y);
    } else {
        printf("Site (%d, %d) is out of bounds!\n", x, y);
    }
}

// Check if a site is open
bool is_open(Percolation *perc, int x, int y) {
    if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
        return perc->grid[x][y] == OPENED;
    }
    return false;
}

// Connect sites if they are adjacent and open
void check_connection(Percolation *perc) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (is_open(perc, i, j)) {
                perc->connected[i][j] = true;
            }
        }
    }
}

// Check if the system percolates from top to bottom
bool percolates(Percolation *perc) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (is_open(perc, 0, j) && perc->connected[0][j]) {
            for (int i = 1; i < GRID_SIZE; i++) {
                if (perc->connected[i][j]) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Simulate the opening of random sites until percolation occurs
void simulate_percolation(Percolation *perc) {
    // Not needed, but left for further enhancement
    // Randomly open sites until percolation occurs
}