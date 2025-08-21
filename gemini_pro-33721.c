//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    // Declare variables
    int num1, num2, result;
    float num3, num4, result_float;
    double num5, num6, result_double;

    // Get input from user
    printf("Enter two integers: ");
    scanf("%d %d", &num1, &num2);
    printf("Enter two floating-point numbers: ");
    scanf("%f %f", &num3, &num4);
    printf("Enter two double-precision floating-point numbers: ");
    scanf("%lf %lf", &num5, &num6);

    // Perform arithmetic operations
    result = num1 + num2;
    result_float = num3 + num4;
    result_double = num5 + num6;

    // Display the results
    printf("The sum of %d and %d is %d\n", num1, num2, result);
    printf("The sum of %.2f and %.2f is %.2f\n", num3, num4, result_float);
    printf("The sum of %.10lf and %.10lf is %.10lf\n", num5, num6, result_double);

    // Check if the first number is divisible by the second number
    if (num1 % num2 == 0)
    {
        printf("%d is divisible by %d\n", num1, num2);
    }
    else
    {
        printf("%d is not divisible by %d\n", num1, num2);
    }

    // Calculate the area of a circle
    float radius;
    printf("Enter the radius of a circle: ");
    scanf("%f", &radius);
    float area = M_PI * pow(radius, 2);
    printf("The area of a circle with radius %.2f is %.2f\n", radius, area);

    // Calculate the volume of a sphere
    printf("Enter the radius of a sphere: ");
    scanf("%f", &radius);
    float volume = (4 / 3) * M_PI * pow(radius, 3);
    printf("The volume of a sphere with radius %.2f is %.2f\n", radius, volume);

    // Calculate the distance between two points
    int x1, y1, x2, y2;
    printf("Enter the coordinates of the first point (x1, y1): ");
    scanf("%d %d", &x1, &y1);
    printf("Enter the coordinates of the second point (x2, y2): ");
    scanf("%d %d", &x2, &y2);
    float distance = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
    printf("The distance between the two points is %.2f\n", distance);

    return 0;
}