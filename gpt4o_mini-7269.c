//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159
#define MAX_SHAPES 4

// Define a function pointer type for area calculation
typedef double (*AreaFunc)(void *);

// Define a structure for a generic shape
typedef struct Shape {
    const char *name;
    AreaFunc areaFunc;
    void *params;
} Shape;

// Structure to hold parameters for different shapes
typedef struct CircleParams {
    double radius;
} CircleParams;

typedef struct RectangleParams {
    double width;
    double height;
} RectangleParams;

typedef struct TriangleParams {
    double base;
    double height;
} TriangleParams;

typedef struct SquareParams {
    double side;
} SquareParams;

// Area calculation functions
double calculateCircleArea(void *params) {
    CircleParams *p = (CircleParams *)params;
    return PI * p->radius * p->radius;
}

double calculateRectangleArea(void *params) {
    RectangleParams *p = (RectangleParams *)params;
    return p->width * p->height;
}

double calculateTriangleArea(void *params) {
    TriangleParams *p = (TriangleParams *)params;
    return 0.5 * p->base * p->height;
}

double calculateSquareArea(void *params) {
    SquareParams *p = (SquareParams *)params;
    return p->side * p->side;
}

// Function to shift shape and compute area
void shiftAndCompute(Shape *shapes, int index) {
    if (index < 0 || index >= MAX_SHAPES) {
        printf("Invalid shape index!\n");
        return;
    }
    
    printf("Selected Shape: %s\n", shapes[index].name);
    
    double area = shapes[index].areaFunc(shapes[index].params);
    printf("Area: %.2f\n", area);
}

int main() {
    // Declare and initialize shapes
    CircleParams circleParams = {5.0};
    RectangleParams rectangleParams = {4.0, 6.0};
    TriangleParams triangleParams = {3.0, 4.0};
    SquareParams squareParams = {3.0};

    // Create an array of Shape structures
    Shape shapes[MAX_SHAPES] = {
        {"Circle", calculateCircleArea, &circleParams},
        {"Rectangle", calculateRectangleArea, &rectangleParams},
        {"Triangle", calculateTriangleArea, &triangleParams},
        {"Square", calculateSquareArea, &squareParams},
    };

    int choice;

    while (1) {
        printf("\nChoose a shape to calculate area:\n");
        for (int i = 0; i < MAX_SHAPES; i++) {
            printf("%d: %s\n", i + 1, shapes[i].name);
        }
        printf("Enter your choice (1-%d) or 0 to exit: ", MAX_SHAPES);
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting program.\n");
            break;
        }

        shiftAndCompute(shapes, choice - 1);
    }

    return 0;
}