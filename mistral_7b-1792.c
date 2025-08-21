//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

// Function to find the area of a rectangle
double rectangle_area(double length, double breadth) {
    return length * breadth;
}

// Function to find the area of a square
double square_area(double side) {
    return pow(side, 2);
}

// Function to find the area of a circle
double circle_area(double radius) {
    return M_PI * pow(radius, 2);
}

// Function to find the area of a triangle using Heron's formula
double triangle_area(double a, double b, double c) {
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

// Main function to take user input and call the appropriate function
int main() {
    double length, breadth, side, radius, a, b, c;
    char shape;

    printf("Welcome to the Shape Area Calculator!\n");
    printf("Enter the shape you want to find the area of (R for Rectangle, S for Square, C for Circle, T for Triangle): ");
    scanf("%c", &shape);

    switch(shape) {
        case 'R':
            printf("Enter the length: ");
            scanf("%lf", &length);
            printf("Enter the breadth: ");
            scanf("%lf", &breadth);
            printf("The area of the rectangle is: %.2lf\n", rectangle_area(length, breadth));
            break;
        case 'S':
            printf("Enter the side length: ");
            scanf("%lf", &side);
            printf("The area of the square is: %.2lf\n", square_area(side));
            break;
        case 'C':
            printf("Enter the radius: ");
            scanf("%lf", &radius);
            printf("The area of the circle is: %.2lf\n", circle_area(radius));
            break;
        case 'T':
            printf("Enter the lengths of the sides a, b, and c: ");
            scanf("%lf %lf %lf", &a, &b, &c);
            printf("The area of the triangle is: %.2lf\n", triangle_area(a, b, c));
            break;
        default:
            printf("Invalid shape! Please try again.\n");
    }

    return 0;
}