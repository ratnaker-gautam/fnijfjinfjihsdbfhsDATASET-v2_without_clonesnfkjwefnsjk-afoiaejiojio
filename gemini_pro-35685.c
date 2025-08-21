//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: configurable
#include <stdio.h>
#include <math.h>

// Define the configuration options
#define SHOW_STEPS          1
#define SHOW_INTERMEDIATE   1
#define SHOW_RESULT        1

// Define the function prototypes
double calculate_area(double radius);
void print_steps(double radius, double area);
void print_intermediate(double radius, double area);
void print_result(double area);

// Define the main function
int main() {
    // Get the radius of the circle from the user
    double radius;
    printf("Enter the radius of the circle: ");
    scanf("%lf", &radius);

    // Calculate the area of the circle
    double area = calculate_area(radius);

    // Print the steps of the calculation
    if (SHOW_STEPS) {
        print_steps(radius, area);
    }

    // Print the intermediate results
    if (SHOW_INTERMEDIATE) {
        print_intermediate(radius, area);
    }

    // Print the final result
    if (SHOW_RESULT) {
        print_result(area);
    }

    return 0;
}

// Define the function to calculate the area of the circle
double calculate_area(double radius) {
    return M_PI * pow(radius, 2);
}

// Define the function to print the steps of the calculation
void print_steps(double radius, double area) {
    printf("Steps:\n");
    printf("1. Calculate the radius squared: %lf\n", pow(radius, 2));
    printf("2. Multiply the radius squared by pi: %lf\n", M_PI * pow(radius, 2));
    printf("3. The area of the circle is: %lf\n", area);
}

// Define the function to print the intermediate results
void print_intermediate(double radius, double area) {
    printf("Intermediate results:\n");
    printf("Radius squared: %lf\n", pow(radius, 2));
    printf("Radius squared multiplied by pi: %lf\n", M_PI * pow(radius, 2));
}

// Define the function to print the final result
void print_result(double area) {
    printf("Result:\n");
    printf("The area of the circle is: %lf\n", area);
}