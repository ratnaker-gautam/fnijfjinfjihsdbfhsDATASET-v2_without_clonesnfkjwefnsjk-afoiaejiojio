//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

// Let's define our planet and some cosmic entities on it
int universe[HEIGHT][WIDTH];

// Function Prototypes
void initializeUniverse();
void printUniverse();
void updateUniverse();
int countNeighbors(int x, int y);

// Time to wake up our universe, it's currently snoozing!
int main() {
    initializeUniverse();
    printf("Welcome to the Game of Life! 🌍\n");
    printf("Let's see if our quirky little universe can survive!\n");

    for (int generation = 0; generation < 100; generation++) {
        printf("Generation %d:\n", generation);
        printUniverse();
        updateUniverse();
        usleep(300000);  // Sleep for some time to give the audience a chance to see the evolution
    }

    return 0; // Bye Universe, see you next time!
}

// Initializes our universe with random alive (1) and dead (0) entities
void initializeUniverse() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            universe[i][j] = rand() % 2; // 50% chance of being alive or dead
        }
    }
}

// Prints the current state of our universe's life forms
void printUniverse() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (universe[i][j] == 1) {
                printf("👾");  // An alien emoji for an alive cell!
            } else {
                printf("🌑");  // A moon emoji for a dead cell!
            }
        }
        printf("\n");
    }
}

// Cheers for the update function, where life finds a way! Or not...
void updateUniverse() {
    int newUniverse[HEIGHT][WIDTH]; // Time for some cloning magic!

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(i, j);
            
            // Life's rules - clearly outlined at a cosmic meeting!
            if (universe[i][j] == 1) { // Cell is alive
                newUniverse[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else { // Cell is dead
                newUniverse[i][j] = (neighbors == 3) ? 1 : 0; // A zombie resurrection moment!
            }
        }
    }

    // Let's not forget to swap our old universe with the shiny new one!
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            universe[i][j] = newUniverse[i][j];
        }
    }
}

// Counts the number of neighboring live cells, like a nosy neighbor counts your guests
int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // No counting ourselves, thank you very much!
            int newX = x + i;
            int newY = y + j;
            // Check boundaries like a lifeguard at the universe's pool
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                count += universe[newX][newY];
            }
        }
    }
    return count; // Reporting the neighbor count to the cosmic council
}