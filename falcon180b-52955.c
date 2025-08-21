//Falcon-180B DATASET v1.0 Category: Educational ; Style: shape shifting
#include <stdio.h>

// Define the shape struct
typedef struct {
    int width;
    int height;
    int x;
    int y;
} Shape;

// Define the functions for creating and manipulating shapes
Shape createRectangle(int width, int height, int x, int y);
Shape createCircle(int radius, int x, int y);
void moveShape(Shape* shape, int x, int y);
void drawShape(Shape shape);

// Main function
int main() {
    // Create a rectangle
    Shape rectangle = createRectangle(50, 50, 0, 0);

    // Draw the rectangle
    drawShape(rectangle);

    // Move the rectangle
    moveShape(&rectangle, 100, 100);
    drawShape(rectangle);

    // Create a circle
    Shape circle = createCircle(25, 150, 200);

    // Draw the circle
    drawShape(circle);

    // Move the circle
    moveShape(&circle, 250, 250);
    drawShape(circle);

    return 0;
}

// Function for creating a rectangle
Shape createRectangle(int width, int height, int x, int y) {
    Shape rectangle;
    rectangle.width = width;
    rectangle.height = height;
    rectangle.x = x;
    rectangle.y = y;
    return rectangle;
}

// Function for creating a circle
Shape createCircle(int radius, int x, int y) {
    Shape circle;
    circle.width = 2 * radius;
    circle.height = 2 * radius;
    circle.x = x - radius;
    circle.y = y - radius;
    return circle;
}

// Function for moving a shape
void moveShape(Shape* shape, int x, int y) {
    shape->x += x;
    shape->y += y;
}

// Function for drawing a shape
void drawShape(Shape shape) {
    if (shape.width % 2 == 0) {
        printf("+--+");
    } else {
        printf("+--+");
    }

    for (int i = 0; i < shape.width; i++) {
        printf("-");
    }

    printf("+\n");
}