//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: artistic
// Artistic Simulation of a Paint Splatter

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480

// Structure to hold the paint splatter data
typedef struct {
    int x; // position of the splatter on the canvas
    int y; // position of the splatter on the canvas
    int size; // size of the splatter
    int color; // color of the splatter
} Splatter;

// Array to store all the splatters
Splatter splatters[100];

// Function to generate a random splatter
void generateSplatter(void) {
    int x, y, size, color;

    // Generate random coordinates and size
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    size = rand() % 10 + 1;

    // Generate random color
    color = rand() % 16;

    // Add the splatter to the array
    splatters[rand() % 100] = (Splatter) {x, y, size, color};
}

// Function to draw the splatters on the canvas
void drawSplatters(void) {
    int i;

    // Loop through all the splatters and draw each one
    for (i = 0; i < 100; i++) {
        // Draw a circle at the current splatter position
        printf("(-%.2f,%.2f) %d %d\n",
               splatters[i].x * 0.01, splatters[i].y * 0.01,
               splatters[i].size, splatters[i].color);
    }
}

// Main function
int main(void) {
    int i;

    // Initialize the canvas with random splatters
    for (i = 0; i < 100; i++) {
        generateSplatter();
    }

    // Draw the splatters on the canvas
    drawSplatters();

    return 0;
}