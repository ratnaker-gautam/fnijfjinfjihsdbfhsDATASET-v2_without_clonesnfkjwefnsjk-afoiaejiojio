//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef enum {
    CIRCLE,
    SQUARE
} ShapeType;

typedef struct {
    ShapeType type;
    union {
        struct {
            double radius;
        } circle;
        struct {
            double side;
        } square;
    };
} Shape;

void createCircle(Shape** shape, double radius) {
    *shape = (Shape*)malloc(sizeof(Shape));
    if (!*shape) {
        fprintf(stderr, "Memory allocation failed for Circle\n");
        exit(EXIT_FAILURE);
    }
    (*shape)->type = CIRCLE;
    (*shape)->circle.radius = radius;
}

void createSquare(Shape** shape, double side) {
    *shape = (Shape*)malloc(sizeof(Shape));
    if (!*shape) {
        fprintf(stderr, "Memory allocation failed for Square\n");
        exit(EXIT_FAILURE);
    }
    (*shape)->type = SQUARE;
    (*shape)->square.side = side;
}

void displayShape(const Shape* shape) {
    if (!shape) {
        printf("Shape does not exist.\n");
        return;
    }

    switch (shape->type) {
        case CIRCLE:
            printf("Shape: Circle, Radius: %.2f, Area: %.2f\n",
                   shape->circle.radius,
                   M_PI * shape->circle.radius * shape->circle.radius);
            break;
        case SQUARE:
            printf("Shape: Square, Side: %.2f, Area: %.2f\n",
                   shape->square.side,
                   shape->square.side * shape->square.side);
            break;
    }
}

double calculatePerimeter(const Shape* shape) {
    switch (shape->type) {
        case CIRCLE:
            return 2 * M_PI * shape->circle.radius;
        case SQUARE:
            return 4 * shape->square.side;
    }
    return 0.0; // Default return; should not reach here.
}

void freeShape(Shape* shape) {
    free(shape);
}

int main() {
    Shape* myShape = NULL;

    // Create Circle
    createCircle(&myShape, 5.0);
    displayShape(myShape);
    printf("Perimeter: %.2f\n\n", calculatePerimeter(myShape));

    // Free memory for Circle
    freeShape(myShape);

    // Create Square
    createSquare(&myShape, 4.0);
    displayShape(myShape);
    printf("Perimeter: %.2f\n\n", calculatePerimeter(myShape));

    // Free memory for Square
    freeShape(myShape);

    return 0;
}