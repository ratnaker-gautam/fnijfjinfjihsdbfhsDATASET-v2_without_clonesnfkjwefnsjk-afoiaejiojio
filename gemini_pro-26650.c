//GEMINI-pro DATASET v1.0 Category: Educational ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Get ready for the excitement!
int main() {
    srand(time(NULL)); // Prepare the random number generator
    
    // Declare an array of vibrant colors
    const char *colors[] = {"Crimson", "Azure", "Viridian", "Amber", "Magenta"};
    int num_colors = sizeof(colors) / sizeof(colors[0]); // Count those colors!
    
    // Create a dazzling array of shapes
    const char *shapes[] = {"Circle", "Square", "Triangle", "Star", "Heart"};
    int num_shapes = sizeof(shapes) / sizeof(shapes[0]); // Count those shapes!
    
    // Prepare to paint a masterpiece
    printf("Behold, the Canvas of Wonder!\n");
    
    // Randomly choose a color and shape
    int color_index = rand() % num_colors;
    int shape_index = rand() % num_shapes;
    
    // Reveal the vibrant creation
    printf("With a stroke of genius, a %s %s emerges!\n", colors[color_index], shapes[shape_index]);
    
    // Dynamically adjust the canvas size based on the shape's uniqueness
    int canvas_width, canvas_height;
    switch (shape_index) {
        case 0: // Circle
            canvas_width = canvas_height = 10;
            printf("Behold, a circular canvas of radius %d!\n", canvas_width / 2);
            break;
        case 1: // Square
            canvas_width = canvas_height = 8;
            printf("Marvel at this square canvas of side length %d!\n", canvas_width);
            break;
        case 2: // Triangle
            canvas_width = 12;
            canvas_height = 8;
            printf("Witness the triangular canvas with base %d and height %d!\n", canvas_width, canvas_height);
            break;
        case 3: // Star
            canvas_width = canvas_height = 10;
            printf("Gaze upon this starry canvas with %d points!\n", 5);
            break;
        case 4: // Heart
            canvas_width = 10;
            canvas_height = 8;
            printf("Feel the love on this heart-shaped canvas!\n");
            break;
    }
    
    // Draw the canvas with corresponding dimensions
    printf("\n");
    for (int i = 0; i < canvas_height; i++) {
        for (int j = 0; j < canvas_width; j++) {
            printf("*");
        }
        printf("\n");
    }
    
    printf("\nPrepare yourself for the grand unveiling of your masterpiece!");
    return 0;
}