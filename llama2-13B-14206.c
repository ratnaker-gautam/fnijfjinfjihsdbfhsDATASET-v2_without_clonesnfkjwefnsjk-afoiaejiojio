//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159
#define EULER_NUMBER 0.57721566490153286060651209

int main() {
    int num1, num2, sum;
    double result;
    char op;

    printf("Welcome to the C Math Exercise Program!\n");

    // Exercise 1: Evaluate the expression (2 + 3) * 4
    printf("Enter the first number: ");
    scanf("%d", &num1);
    printf("Enter the second number: ");
    scanf("%d", &num2);
    result = (double) (num1 + num2) * 4;
    printf("The result of (2 + 3) * 4 is: %f\n", result);

    // Exercise 2: Calculate the value of Euler's Number
    printf("Enter the value of n: ");
    scanf("%d", &num1);
    result = pow(EULER_NUMBER, num1);
    printf("The value of Euler's Number to the power of %d is: %f\n", num1, result);

    // Exercise 3: Calculate the circumference of a circle with radius 5
    printf("Enter the value of radius: ");
    scanf("%d", &num2);
    result = 2 * PI * num2;
    printf("The circumference of a circle with radius %d is: %f\n", num2, result);

    // Exercise 4: Calculate the area of a circle with radius 4
    printf("Enter the value of radius: ");
    scanf("%d", &num2);
    result = PI * num2 * num2;
    printf("The area of a circle with radius %d is: %f\n", num2, result);

    // Exercise 5: Calculate the value of sin(PI/2)
    printf("Enter the value of angle (in radians): ");
    scanf("%f", &result);
    printf("The value of sin(%f) is: %f\n", PI/2, result);

    // Exercise 6: Calculate the value of cos(PI/2)
    printf("Enter the value of angle (in radians): ");
    scanf("%f", &result);
    printf("The value of cos(%f) is: %f\n", PI/2, result);

    return 0;
}