//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

void calculate(int choice, float num1, float num2) {
    switch (choice) {
        case 1:
            printf("The addition of %f and %f is %f.\n", num1, num2, num1 + num2);
            break;
        case 2:
            printf("The subtraction of %f and %f is %f.\n", num1, num2, num1 - num2);
            break;
        case 3:
            printf("The multiplication of %f and %f is %f.\n", num1, num2, num1 * num2);
            break;
        case 4:
            printf("The division of %f and %f is %f.\n", num1, num2, num1 / num2);
            break;
        case 5:
            printf("The exponentiation of %f and %f is %f.\n", num1, num2, pow(num1, num2));
            break;
        case 6:
            printf("The square root of %f is %f.\n", num1, sqrt(num1));
            break;
        case 7:
            printf("The tangent of %f is %f.\n", num1, tan(num1));
            break;
        case 8:
            printf("The sine of %f is %f.\n", num1, sin(num1));
            break;
        case 9:
            printf("The cosine of %f is %f.\n", num1, cos(num1));
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }
}

int main() {
    int choice;
    float num1, num2;

    printf("Enter your choice:\n");
    scanf("%d", &choice);

    printf("Enter the first number:\n");
    scanf("%f", &num1);

    printf("Enter the second number:\n");
    scanf("%f", &num2);

    calculate(choice, num1, num2);

    return 0;
}