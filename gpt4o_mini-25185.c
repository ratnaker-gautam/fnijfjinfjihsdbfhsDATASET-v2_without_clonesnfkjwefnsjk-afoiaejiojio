//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: imaginative
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define a point structure
typedef struct {
    double x;
    double y;
} Point;

// Define a triangle structure
typedef struct {
    Point a;
    Point b;
    Point c;
} Triangle;

// Function prototypes
double calculate_area(Triangle t);
double distance(Point p1, Point p2);
void print_triangle(Triangle t);
Triangle get_user_input();

int main() {
    printf("Welcome to the Triangle Area Calculator!\n");
    // Get triangle input from user
    Triangle t = get_user_input();
    // Print the triangle points
    print_triangle(t);
    
    // Calculate area
    double area = calculate_area(t);
    printf("The area of the triangle is: %.2f\n", area);

    return 0;
}

// Function to calculate the area of a triangle using Heron's formula
double calculate_area(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    
    double s = (a + b + c) / 2; // semi-perimeter
    
    // Area = sqrt(s * (s-a) * (s-b) * (s-c))
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to print the triangle points
void print_triangle(Triangle t) {
    printf("Triangle vertices:\n");
    printf("A(%.2f, %.2f)\n", t.a.x, t.a.y);
    printf("B(%.2f, %.2f)\n", t.b.x, t.b.y);
    printf("C(%.2f, %.2f)\n", t.c.x, t.c.y);
}

// Function to get triangle points from user input
Triangle get_user_input() {
    Triangle t;
    printf("Enter the coordinates of the triangle's vertices:\n");

    printf("Point A (x y): ");
    scanf("%lf %lf", &t.a.x, &t.a.y);

    printf("Point B (x y): ");
    scanf("%lf %lf", &t.b.x, &t.b.y);

    printf("Point C (x y): ");
    scanf("%lf %lf", &t.c.x, &t.c.y);

    return t;
}