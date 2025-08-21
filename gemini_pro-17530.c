//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the struct for a point
typedef struct point {
    double x;
    double y;
} point;

// Define the struct for a line
typedef struct line {
    point p1;
    point p2;
} line;

// Function to generate a random point
point generate_random_point() {
    point p;
    // Generate a random x-coordinate
    p.x = (double)rand() / RAND_MAX;
    // Generate a random y-coordinate
    p.y = (double)rand() / RAND_MAX;
    return p;
}

// Function to generate a random line
line generate_random_line() {
    line l;
    // Generate two random points
    l.p1 = generate_random_point();
    l.p2 = generate_random_point();
    return l;
}

// Function to print a point
void print_point(point p) {
    printf("(%.2f, %.2f) ", p.x, p.y);
}

// Function to print a line
void print_line(line l) {
    printf("Line: ");
    print_point(l.p1);
    print_point(l.p2);
    printf("\n");
}

// Function to calculate the distance between two points
double distance_between_points(point p1, point p2) {
    // Calculate the difference between the x-coordinates
    double dx = p2.x - p1.x;
    // Calculate the difference between the y-coordinates
    double dy = p2.y - p1.y;
    // Calculate the square of the distance
    double distance_squared = dx * dx + dy * dy;
    // Calculate the distance
    double distance = sqrt(distance_squared);
    return distance;
}

// Function to check if two lines intersect
int lines_intersect(line l1, line l2) {
    // Calculate the distance between the four points
    double d1 = distance_between_points(l1.p1, l2.p1);
    double d2 = distance_between_points(l1.p1, l2.p2);
    double d3 = distance_between_points(l1.p2, l2.p1);
    double d4 = distance_between_points(l1.p2, l2.p2);
    // If the sum of the distances between the four points is equal to the sum of the lengths of the two lines, then the lines intersect
    double sum_of_distances = d1 + d2 + d3 + d4;
    double sum_of_lengths = distance_between_points(l1.p1, l1.p2) + distance_between_points(l2.p1, l2.p2);
    if (fabs(sum_of_distances - sum_of_lengths) < 1e-6) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate two random lines
    line l1 = generate_random_line();
    line l2 = generate_random_line();

    // Print the two lines
    print_line(l1);
    print_line(l2);

    // Check if the two lines intersect
    if (lines_intersect(l1, l2)) {
        printf("The two lines intersect.\n");
    } else {
        printf("The two lines do not intersect.\n");
    }

    return 0;
}