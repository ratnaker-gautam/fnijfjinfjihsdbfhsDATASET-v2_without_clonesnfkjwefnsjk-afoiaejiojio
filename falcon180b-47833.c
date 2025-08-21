//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// Define a custom data structure
typedef struct {
    int x;
    int y;
} Point;

// Function to add two Point structures
void add_points(Point* p1, Point* p2) {
    p1->x += p2->x;
    p1->y += p2->y;
}

// Function to subtract two Point structures
void sub_points(Point* p1, Point* p2) {
    p1->x -= p2->x;
    p1->y -= p2->y;
}

// Function to multiply a Point structure by a scalar
void scale_point(Point* p, int scalar) {
    p->x *= scalar;
    p->y *= scalar;
}

// Function to print a Point structure
void print_point(Point* p) {
    printf("(%d, %d)\n", p->x, p->y);
}

// Main function
int main() {
    // Initialize two Point structures
    Point p1 = { 1, 2 };
    Point p2 = { 3, 4 };

    // Add the two Point structures
    add_points(&p1, &p2);
    print_point(&p1); // Output: (4, 6)

    // Subtract the two Point structures
    sub_points(&p1, &p2);
    print_point(&p1); // Output: (-2, -2)

    // Scale the first Point structure by 2
    scale_point(&p1, 2);
    print_point(&p1); // Output: (2, 4)

    return 0;
}