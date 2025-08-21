//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A custom error type for our scientific calculations
typedef enum {
    MATH_ERROR_NONE,
    MATH_ERROR_DIVIDE_BY_ZERO,
    MATH_ERROR_SQRT_OF_NEGATIVE,
    MATH_ERROR_OTHER
} MathError;

// A function to calculate the area of a circle
double calculate_circle_area(double radius) {
    if (radius <= 0) {
        return MATH_ERROR_DIVIDE_BY_ZERO; // Radius cannot be zero or negative
    }
    return M_PI * radius * radius;
}

// A function to calculate the square root of a number
double calculate_square_root(double number) {
    if (number < 0) {
        return MATH_ERROR_SQRT_OF_NEGATIVE; // Square root of a negative number is undefined
    }
    return sqrt(number);
}

// A function to handle errors in our calculations
void handle_error(MathError error) {
    switch (error) {
        case MATH_ERROR_NONE:
            printf("No errors occurred.\n");
            break;
        case MATH_ERROR_DIVIDE_BY_ZERO:
            printf("Error: Division by zero is undefined.\n");
            break;
        case MATH_ERROR_SQRT_OF_NEGATIVE:
            printf("Error: Square root of a negative number is undefined.\n");
            break;
        case MATH_ERROR_OTHER:
        default:
            printf("An unknown error occurred.\n");
            break;
    }
}

int main() {
    // Calculate the area of a circle with radius 5
    double circle_area = calculate_circle_area(5.0);
    if (circle_area == MATH_ERROR_DIVIDE_BY_ZERO) {
        handle_error(circle_area);
        return EXIT_FAILURE;
    }
    printf("The area of the circle is: %f\n", circle_area);

    // Calculate the square root of -1
    double square_root = calculate_square_root(-1.0);
    if (square_root == MATH_ERROR_SQRT_OF_NEGATIVE) {
        handle_error(square_root);
        return EXIT_FAILURE;
    }
    printf("The square root of -1 is: %f\n", square_root);

    return EXIT_SUCCESS;
}