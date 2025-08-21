//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <string.h>

#define NUM_SHAPES 3

typedef struct {
    char shapeType[10];
    double dimension1;
    double dimension2; // Used for rectangle and triangle base/height
    double area;
} Shape;

void* calculateArea(void* arg) {
    Shape* shape = (Shape*) arg;

    if (strcmp(shape->shapeType, "circle") == 0) {
        shape->area = M_PI * shape->dimension1 * shape->dimension1; // Area = πr²
    } else if (strcmp(shape->shapeType, "rectangle") == 0) {
        shape->area = shape->dimension1 * shape->dimension2; // Area = length * width
    } else if (strcmp(shape->shapeType, "triangle") == 0) {
        shape->area = 0.5 * shape->dimension1 * shape->dimension2; // Area = 0.5 * base * height
    } else {
        fprintf(stderr, "Unknown shape type: %s\n", shape->shapeType);
        shape->area = 0;
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_SHAPES];
    Shape shapes[NUM_SHAPES];
    
    // Initialize shape data
    strcpy(shapes[0].shapeType, "circle");
    shapes[0].dimension1 = 5.0; // radius
    
    strcpy(shapes[1].shapeType, "rectangle");
    shapes[1].dimension1 = 4.0; // length
    shapes[1].dimension2 = 6.0; // width
    
    strcpy(shapes[2].shapeType, "triangle");
    shapes[2].dimension1 = 3.0; // base
    shapes[2].dimension2 = 4.0; // height

    // Create threads to calculate areas
    for (int i = 0; i < NUM_SHAPES; i++) {
        if (pthread_create(&threads[i], NULL, calculateArea, (void*) &shapes[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_SHAPES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the results
    printf("Calculated Areas:\n");
    for (int i = 0; i < NUM_SHAPES; i++) {
        printf("Shape: %s, Area: %.2f\n", shapes[i].shapeType, shapes[i].area);
    }

    return 0;
}