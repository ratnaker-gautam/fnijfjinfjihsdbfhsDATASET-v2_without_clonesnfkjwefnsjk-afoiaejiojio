//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: safe
#include <stdio.h>
#include <stdlib.h>

// Define a custom data structure to store our data
typedef struct {
    int x;
    int y;
} Point;

// Create a function to allocate memory for a Point
Point* createPoint(int x, int y) {
    // Allocate memory for the Point
    Point* point = (Point*)malloc(sizeof(Point));

    // Check if the memory allocation was successful
    if (point == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for Point.\n");
        exit(1);
    }

    // Set the x and y coordinates of the Point
    point->x = x;
    point->y = y;

    // Return the pointer to the Point
    return point;
}

// Create a function to free the memory allocated for a Point
void destroyPoint(Point* point) {
    // Check if the pointer to the Point is NULL
    if (point == NULL) {
        return;
    }

    // Free the memory allocated for the Point
    free(point);
}

// Create a function to print the coordinates of a Point
void printPoint(const Point* point) {
    // Check if the pointer to the Point is NULL
    if (point == NULL) {
        return;
    }

    // Print the x and y coordinates of the Point
    printf("(%d, %d)\n", point->x, point->y);
}

// Create a function to test the memory management functions
int main() {
    // Create a Point
    Point* point = createPoint(3, 4);

    // Print the coordinates of the Point
    printPoint(point);

    // Free the memory allocated for the Point
    destroyPoint(point);

    return 0;
}