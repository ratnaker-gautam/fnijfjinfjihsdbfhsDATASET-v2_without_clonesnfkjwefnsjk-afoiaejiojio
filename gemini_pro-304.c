//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main()
{
    // Hello, wonderful world of arithmetic!
    int num1 = 5, num2 = 10, result;

    // Let's have a calculation party!
    result = num1 + num2;
    printf("Yay! The sum of %d and %d is %d.\n", num1, num2, result);

    result = num2 - num1;
    printf("Wow! The difference between %d and %d is %d.\n", num2, num1, result);

    result = num1 * num2;
    printf("Ta-da! The product of %d and %d is %d.\n", num1, num2, result);

    result = num2 / num1;
    printf("Hooray! The quotient of %d divided by %d is %d.\n", num2, num1, result);

    result = num2 % num1;
    printf("Cool! The remainder of %d divided by %d is %d.\n", num2, num1, result);

    // Time for some fancy tricks!
    double num3 = 5.5, num4 = 2.3, result2;

    result2 = num3 + num4;
    printf("Woah! The sum of %f and %f is %f.\n", num3, num4, result2);

    result2 = num4 - num3;
    printf("Amazing! The difference between %f and %f is %f.\n", num4, num3, result2);

    result2 = num3 * num4;
    printf("Super! The product of %f and %f is %f.\n", num3, num4, result2);

    result2 = num4 / num3;
    printf("Fantastic! The quotient of %f divided by %f is %f.\n", num4, num3, result2);

    // Let's explore some math functions!
    double base = 2, exponent = 3;
    double result3;

    result3 = pow(base, exponent);
    printf("Eureka! %f raised to the power of %f is %f.\n", base, exponent, result3);

    double angle = 45;
    double result4;

    result4 = sin(angle * M_PI / 180);
    printf("Marvelous! The sine of 45 degrees is %f.\n", result4);

    result4 = cos(angle * M_PI / 180);
    printf("Incredible! The cosine of 45 degrees is %f.\n", result4);

    result4 = tan(angle * M_PI / 180);
    printf("Fantastic! The tangent of 45 degrees is %f.\n", result4);

    // Arithmetic can be so much fun!
    return 0;
}