//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SHAPES 5
#define MAX_SIZE 10

typedef struct {
    char* name;
    int sides;
    int(*area)(int); // pointer to function to calculate area
} Shape;

// Function prototypes
int calculate_circle_area(int radius);
int calculate_square_area(int side);
int calculate_triangle_area(int base);
void display_shape_area(Shape shape, int size);
void display_shapes(Shape* shapes, int count);

int main() {
    Shape shapes[MAX_SHAPES];

    // Defining shapes
    shapes[0].name = "Circle";
    shapes[0].sides = 0; // Circle has no sides
    shapes[0].area = calculate_circle_area;

    shapes[1].name = "Square";
    shapes[1].sides = 4;
    shapes[1].area = calculate_square_area;

    shapes[2].name = "Triangle";
    shapes[2].sides = 3;
    shapes[2].area = calculate_triangle_area;

    shapes[3].name = "Pentagon";
    shapes[3].sides = 5;
    shapes[3].area = calculate_square_area; // Placeholder for pentagon area

    shapes[4].name = "Hexagon";
    shapes[4].sides = 6;
    shapes[4].area = calculate_square_area; // Placeholder for hexagon area

    printf("Welcome to the Shape Area Calculator!\n");

    // Seed random number generator
    srand(time(NULL));

    for (int i = 0; i < MAX_SHAPES; i++) {
        // Generate a random size for each shape
        int size = rand() % MAX_SIZE + 1; // Random size between 1 and MAX_SIZE
        display_shape_area(shapes[i], size);
    }

    printf("Thank you for using the Shape Area Calculator. Goodbye!\n");
    return 0;
}

// Function to calculate the area of a circle
int calculate_circle_area(int radius) {
    return (int)(3.14 * radius * radius); // Using 3.14 for Pi
}

// Function to calculate the area of a square
int calculate_square_area(int side) {
    return side * side;
}

// Function to calculate the area of a triangle
int calculate_triangle_area(int base) {
    return (int)(0.5 * base * base); // Assuming height = base for simplicity
}

// Function to display shape area
void display_shape_area(Shape shape, int size) {
    printf("Calculating area for shape: %s with size: %d\n", shape.name, size);
    int area = shape.area(size);
    printf("The area of the %s with size %d is: %d\n", shape.name, size, area);
}

// Function to display all shapes information (optional)
void display_shapes(Shape* shapes, int count) {
    for (int i = 0; i < count; i++) {
        printf("Shape: %s, Sides: %d\n", shapes[i].name, shapes[i].sides);
    }
}