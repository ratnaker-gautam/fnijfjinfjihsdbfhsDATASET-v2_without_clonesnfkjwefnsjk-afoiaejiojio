//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define a struct to represent a 2D point
typedef struct {
    double x;
    double y;
} Point;

// Define a function to calculate the distance between two points
double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

// Define a function to generate a random point within a square
Point random_point(double xmin, double xmax, double ymin, double ymax) {
    Point p;
    p.x = rand() % (int)(xmax - xmin + 1) + xmin;
    p.y = rand() % (int)(ymax - ymin + 1) + ymin;
    return p;
}

// Define a function to generate a random set of points within a square
void generate_points(int n, double xmin, double xmax, double ymin, double ymax) {
    Point points[n];
    for (int i = 0; i < n; i++) {
        points[i] = random_point(xmin, xmax, ymin, ymax);
    }
}

int main() {
    srand(time(0));

    // Generate 10 random points within a 10x10 square
    Point points[10];
    generate_points(10, 0, 10, 0, 10);

    // Calculate the total distance between all pairs of points
    double total_distance = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = i + 1; j < 10; j++) {
            total_distance += distance(points[i], points[j]);
        }
    }

    // Print the total distance
    printf("The total distance between all pairs of points is: %.2lf\n", total_distance);

    return 0;
}