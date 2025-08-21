//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the area of a triangle
double triangleArea(double base, double height) {
    return 0.5 * base * height;
}

// Function to calculate the volume of a sphere
double sphereVolume(double radius) {
    return (4.0 / 3.0) * M_PI * pow(radius, 3);
}

// Function to calculate the surface area of a sphere
double sphereSurfaceArea(double radius) {
    return 4.0 * M_PI * pow(radius, 2);
}

// Function to calculate the hypotenuse of a right triangle
double hypotenuse(double a, double b) {
    return sqrt(pow(a, 2) + pow(b, 2));
}

// Function to calculate the area of a circle
double circleArea(double radius) {
    return M_PI * pow(radius, 2);
}

// Function to calculate the circumference of a circle
double circleCircumference(double radius) {
    return 2.0 * M_PI * radius;
}

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the nth Fibonacci number
int fibonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

int main() {
    // Declare variables
    double base, height, radius, a, b;
    int n;

    // Get input from the user
    printf("Enter the base and height of the triangle: ");
    scanf("%lf %lf", &base, &height);

    printf("Enter the radius of the sphere: ");
    scanf("%lf", &radius);

    printf("Enter the sides of the right triangle: ");
    scanf("%lf %lf", &a, &b);

    printf("Enter the radius of the circle: ");
    scanf("%lf", &radius);

    printf("Enter the number for factorial: ");
    scanf("%d", &n);

    printf("Enter the number for Fibonacci: ");
    scanf("%d", &n);

    // Calculate the results
    double triangleAreaResult = triangleArea(base, height);
    double sphereVolumeResult = sphereVolume(radius);
    double sphereSurfaceAreaResult = sphereSurfaceArea(radius);
    double hypotenuseResult = hypotenuse(a, b);
    double circleAreaResult = circleArea(radius);
    double circleCircumferenceResult = circleCircumference(radius);
    int factorialResult = factorial(n);
    int fibonacciResult = fibonacci(n);

    // Print the results
    printf("The area of the triangle is: %.2lf\n", triangleAreaResult);
    printf("The volume of the sphere is: %.2lf\n", sphereVolumeResult);
    printf("The surface area of the sphere is: %.2lf\n", sphereSurfaceAreaResult);
    printf("The hypotenuse of the right triangle is: %.2lf\n", hypotenuseResult);
    printf("The area of the circle is: %.2lf\n", circleAreaResult);
    printf("The circumference of the circle is: %.2lf\n", circleCircumferenceResult);
    printf("The factorial of %d is: %d\n", n, factorialResult);
    printf("The %dth Fibonacci number is: %d\n", n, fibonacciResult);

    return 0;
}