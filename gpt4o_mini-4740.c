//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

// Let's call our universe a "Bling Bling" because it sparkles with life!
char universe[HEIGHT][WIDTH];

// Function prototypes
void initializeUniverse();
void printUniverse();
void updateUniverse();
int countNeighbors(int x, int y);
void randomBlingEffect();
void waitForUser();

// Main function
int main() {
    initializeUniverse();

    while (1) {
        printUniverse();
        updateUniverse();
        usleep(500000); // Half a second delay
        randomBlingEffect();
        
        // Comment this line if you want a non-stop universe
        waitForUser();
    }

    return 0;
}

// Initialize the universe, sparkly style!
void initializeUniverse() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Randomly filling with life and death
            universe[y][x] = (rand() % 2) ? '*' : ' '; // Life is a chance!
        }
    }
}

// Print the fabulous universe!
void printUniverse() {
    system("clear"); // Clear the terminal to see new universe!
    printf("Welcome to the Bling Bling Universe!\n");
    printf("Here's what the universe looks like:\n");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", universe[y][x]);
        }
        printf("\n");
    }
}

// Update the universe according to Game of Life rules!
void updateUniverse() {
    char newUniverse[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(x, y);

            // Apply the Game of Life rules
            if (universe[y][x] == '*' && (neighbors < 2 || neighbors > 3)) {
                newUniverse[y][x] = ' '; // Underpopulation or overpopulation
            } else if (universe[y][x] == ' ' && neighbors == 3) {
                newUniverse[y][x] = '*'; // Reproduction, oh là là!
            } else {
                newUniverse[y][x] = universe[y][x]; // Stay as you are, buddy
            }
        }
    }

    // Update the old universe to the new one
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            universe[y][x] = newUniverse[y][x];
        }
    }
}

// Count the number of alive neighbors around a cell
int countNeighbors(int x, int y) {
    int count = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Ignore the cell itself

            int newX = x + dx;
            int newY = y + dy;

            // Wrap around the edges
            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                count += (universe[newY][newX] == '*') ? 1 : 0;
            }
        }
    }

    return count;
}

// Add some bling-bling randomness to make it more fun
void randomBlingEffect() {
    int randomEffect = rand() % 2;
    if (randomEffect) {
        printf("💎 A random sparkle just happened! 💎\n");
    }
}

// Wait for user input to go to the next iteration (unless specified to run forever).
void waitForUser() {
    printf("Press Enter to continue or type 'q' to quit... ");
    char input[10];
    fgets(input, sizeof(input), stdin);
    if (input[0] == 'q') {
        exit(0); // Quit the universe, tough choice
    }
}