//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Sherlock Holmes
// Welcome to the Sherlock Holmes GPS Navigation Simulator! In this simulation, you will assist Sherlock Holmes in navigating the streets of Victorian London. Use your wits and the clues provided to guide his journey.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define commands
#define NORTH 'N'
#define EAST 'E'
#define SOUTH 'S'
#define WEST 'W'
#define QUIT 'Q'

// Define the map of London
char map[10][10] = {
    {'P', 'a', 'd', 'd', 'i', 'n', 'g', 't', 'o', 'n'},
    {'V', 'i', 'c', 't', 'o', 'r', 'i', 'a', 's', 't'},
    {'B', 'a', 'k', 'e', 'r', 's', 't', 'r', 'e', 'e'},
    {'M', 'a', 'r', 'y', 'l', 'e', 'b', 'o', 'n', 'e'},
    {'R', 'e', 'g', 'e', 'n', 't', 's', 't', 'r', 'e'},
    {'H', 'y', 'd', 'e', 'p', 'a', 'r', 'k', 'c', 'o'},
    {'L', 'e', 'i', 'c', 'e', 's', 't', 'e', 'r', 's'},
    {'C', 'h', 'a', 'r', 'i', 'n', 'g', 'c', 'r', 'o'},
    {'S', 'o', 'h', 'o', 's', 'q', 'u', 'a', 'r', 'e'},
    {'W', 'a', 't', 's', 'o', 'n', 's', 't', 'r', 'e'},
};

// Define Sherlock Holmes' current position
int row = 0, col = 0;

// Main function
int main() {
    char command;

    // Print welcome message
    printf("Welcome to the Sherlock Holmes GPS Navigation Simulator!\n");

    // Print the map
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    // Print Sherlock Holmes' current position
    printf("Sherlock Holmes is currently located at %c%d.\n", 'A' + row, col + 1);

    // Get user input
    while ((command = getchar()) != QUIT) {
        // Process command
        switch (command) {
            case NORTH:
                if (row > 0) {
                    row--;
                }
                break;
            case EAST:
                if (col < 9) {
                    col++;
                }
                break;
            case SOUTH:
                if (row < 9) {
                    row++;
                }
                break;
            case WEST:
                if (col > 0) {
                    col--;
                }
                break;
            default:
                printf("Invalid command. Please enter N, E, S, W, or Q to quit.\n");
        }

        // Print Sherlock Holmes' current position
        printf("Sherlock Holmes is now located at %c%d.\n", 'A' + row, col + 1);
    }

    // Print goodbye message
    printf("Thank you for using the Sherlock Holmes GPS Navigation Simulator!\n");

    return 0;
}