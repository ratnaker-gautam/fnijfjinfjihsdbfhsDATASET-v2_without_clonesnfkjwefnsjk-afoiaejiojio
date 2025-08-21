//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the structure for a geometric shape
typedef struct {
    int x, y; // Coordinates
    int w, h; // Dimensions
} shape_t;

// Define a function to calculate the area of a shape
double area(shape_t *shape) {
    return shape->w * shape->h;
}

// Define a function to calculate the perimeter of a shape
double perimeter(shape_t *shape) {
    return 2 * (shape->w + shape->h);
}

// Define a function to draw a shape on the console
void draw(shape_t *shape, char color) {
    printf(" drew a %c%c shape with dimensions %dx%d\n",
           color == 'R' ? '(' : '(', shape->w, shape->h);
    for (int i = 0; i < shape->h; i++) {
        for (int j = 0; j < shape->w; j++) {
            printf("%c", color == 'R' ? ' ' : '*');
        }
        printf("\n");
    }
    printf("%c%c\n", color == 'R' ? ')' : ')');
}

int main() {
    // Create an array of shape structures
    shape_t shapes[5];
    shapes[0].x = 0; shapes[0].y = 0; shapes[0].w = 5; shapes[0].h = 5;
    shapes[1].x = 5; shapes[1].y = 0; shapes[1].w = 3; shapes[1].h = 5;
    shapes[2].x = 0; shapes[2].y = 5; shapes[2].w = 5; shapes[2].h = 3;
    shapes[3].x = 5; shapes[3].y = 5; shapes[3].w = 3; shapes[3].h = 3;
    shapes[4].x = 0; shapes[4].y = 0; shapes[4].w = 1; shapes[4].h = 1;

    // Loop through the array of shapes and calculate their areas and perimeters
    for (int i = 0; i < 5; i++) {
        printf("Shape %d: ", i);
        printf("Area = %.2f\n", area(&shapes[i]));
        printf("Perimeter = %.2f\n", perimeter(&shapes[i]));
    }

    // Loop through the array of shapes and draw them on the console
    for (int i = 0; i < 5; i++) {
        draw(&shapes[i], 'R');
        draw(&shapes[i], 'G');
        draw(&shapes[i], 'B');
    }

    return 0;
}