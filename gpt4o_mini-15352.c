//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

// ANSI escape codes for colored output
const char* reset = "\033[0m";
const char* colors[] = {
    "\033[31m", // Red
    "\033[33m", // Yellow
    "\033[32m", // Green
    "\033[34m", // Blue
    "\033[35m", // Magenta
    "\033[36m", // Cyan
};

// Function to create a pixel art representation of a rainbow
void generateRainbow() {
    char pixelArt[HEIGHT][WIDTH+1] = {
        "####################",
        "####################",
        "#######      #######",
        "######        ######",
        "#####          #####",
        "####            ####",
        "###              ###",
        "##                ##",
        "#                  #",
        "####################",
    };

    // Loop to print pixel art with colors
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (pixelArt[i][j] == '#') {
                // Assign a color based on the row
                if (i < 7) {
                    printf("%s#%s", colors[0], reset); // Red
                } else if (i < 8) {
                    printf("%s#%s", colors[1], reset); // Yellow
                } else if (i < 9) {
                    printf("%s#%s", colors[2], reset); // Green
                } else {
                    printf("%s#%s", colors[3], reset); // Blue
                }
            } else {
                printf(" "); // Space for empty area
            }
        }
        printf("\n");
    }
}

// Main function to start the program
int main() {
    system("clear"); // Clear the terminal screen
    printf("Welcome to the Pixel Art Rainbow Generator!\n");
    printf("Here's your beautiful rainbow in pixel art:\n");
    
    generateRainbow(); // Generate and display the pixel art

    printf("Enjoy your colorful output! Press Enter to exit.");
    getchar(); // Await user input to close the program

    return 0;
}