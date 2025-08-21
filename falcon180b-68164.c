//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of vertices in the polygon
#define NUM_VERTICES 4

// Define the coordinates of the vertices
double vertices[NUM_VERTICES][2] = {
    {0.0, 0.0},
    {1.0, 0.0},
    {1.0, 1.0},
    {0.0, 1.0}
};

// Define the function to calculate the area of the polygon
double calculate_area(double vertices[NUM_VERTICES][2]) {
    double area = 0.0;
    int i;

    for (i = 0; i < NUM_VERTICES; i++) {
        int j = (i + 1) % NUM_VERTICES;
        area += vertices[i][0] * vertices[j][1] - vertices[j][0] * vertices[i][1];
    }

    return area / 2.0;
}

// Define the function to calculate the perimeter of the polygon
double calculate_perimeter(double vertices[NUM_VERTICES][2]) {
    double perimeter = 0.0;
    int i;

    for (i = 0; i < NUM_VERTICES; i++) {
        int j = (i + 1) % NUM_VERTICES;
        perimeter += sqrt(pow(vertices[i][0] - vertices[j][0], 2.0) + pow(vertices[i][1] - vertices[j][1], 2.0));
    }

    return perimeter;
}

// Define the main function
int main() {
    int i;

    printf("The area of the polygon is %.2lf\n", calculate_area(vertices));
    printf("The perimeter of the polygon is %.2lf\n", calculate_perimeter(vertices));

    return 0;
}