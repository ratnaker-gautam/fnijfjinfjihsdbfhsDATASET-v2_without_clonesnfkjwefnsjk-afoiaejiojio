//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: portable
#include <stdio.h>
#include <math.h>

// Function prototypes
double circle_area(double radius);
double rectangle_area(double length, double width);
double square_area(double side_length);

int main() {
    double user_input, length, width, side_length, radius;
    int choice;

    // Menu display
    printf("Welcome to Shape Area Calculator!\n");
    printf("1. Circle\n");
    printf("2. Rectangle\n");
    printf("3. Square\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter the radius of the circle: ");
            scanf("%lf", &radius);
            printf("The area of the circle is: %lf\n", circle_area(radius));
            break;

        case 2:
            printf("Enter the length of the rectangle: ");
            scanf("%lf", &length);
            printf("Enter the width of the rectangle: ");
            scanf("%lf", &width);
            printf("The area of the rectangle is: %lf\n", rectangle_area(length, width));
            break;

        case 3:
            printf("Enter the side length of the square: ");
            scanf("%lf", &side_length);
            printf("The area of the square is: %lf\n", square_area(side_length));
            break;

        default:
            printf("Invalid choice! Exiting the program...\n");
            return 1;
    }

    return 0;
}

// Circle area calculation function
double circle_area(double radius) {
    return M_PI * pow(radius, 2);
}

// Rectangle area calculation function
double rectangle_area(double length, double width) {
    return length * width;
}

// Square area calculation function
double square_area(double side_length) {
    return pow(side_length, 2);
}