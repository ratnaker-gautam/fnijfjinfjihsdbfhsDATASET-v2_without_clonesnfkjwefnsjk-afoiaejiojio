//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Function to print a pixel with the given character
void printPixel(char pixel) {
    printf("%c", pixel);
}

// Function to draw Sherlock Holmes pixel art
void drawSherlock() {
    // Letter representation of Sherlock's silhouette
    const char *sherlockArt[] = {
        "          .--.",
        "         |o_o |",
        "         |:_/ |",
        "        //   \\ \\",
        "       (|     | )",
        "      /_\\_   _/_\\",
        "      //   \\/   \\\\",
        "     ||  \\_/ \\_  ||",
        "     |||\\   |   /|||",
        "     ||| |     | |||",
        "     ||| |     | |||",
        "     |\\/    |    \\/|",
        "    //|     |     |\\\\",
        "   || |     |     | ||",
        "   || |     |     | ||",
        "   || |_____\\_____ | ||",
        "   ||/            \\||",
    };

    // Print each line of Sherlock's pixel art
    for (int i = 0; i < sizeof(sherlockArt) / sizeof(sherlockArt[0]); i++) {
        printf("%s\n", sherlockArt[i]);
    }
}

// Function to generate a simple border around the pixel art
void drawBorder() {
    printf("\n");
    for (int i = 0; i < 50; i++) {
        printPixel('*');
    }
    printf("\n");
}

// Main function - the entry point of the program
int main() {
    // Set the console output color for a more dramatic effect (if supported)
    printf("\033[1;37m");  // Set bright white color
    
    // Draw a border before the art
    drawBorder();
    
    // Draw the Sherlock pixel art
    drawSherlock();
    
    // Draw a border after the art
    drawBorder();
    
    // Reset color to default
    printf("\033[0m");
    
    return 0;
}