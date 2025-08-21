//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: creative
#include <stdio.h>
#include <math.h>

int main() {
    int operation;
    double num1, num2, result;

    printf("Enter first number: ");
    scanf("%lf", &num1);

    printf("Enter operation: ");
    scanf("%d", &operation);

    switch (operation) {
        case 1:
            printf("Enter second number: ");
            scanf("%lf", &num2);
            result = num1 + num2;
            break;

        case 2:
            printf("Enter second number: ");
            scanf("%lf", &num2);
            result = num1 - num2;
            break;

        case 3:
            printf("Enter second number: ");
            scanf("%lf", &num2);
            result = num1 * num2;
            break;

        case 4:
            printf("Enter second number: ");
            scanf("%lf", &num2);
            result = num1 / num2;
            break;

        case 5:
            printf("Enter number: ");
            scanf("%lf", &num2);
            result = pow(num1, num2);
            break;

        case 6:
            result = sqrt(num1);
            break;

        case 7:
            printf("Enter angle in radians: ");
            scanf("%lf", &num2);
            result = sin(num2);
            break;

        case 8:
            printf("Enter angle in radians: ");
            scanf("%lf", &num2);
            result = cos(num2);
            break;

        case 9:
            printf("Enter angle in radians: ");
            scanf("%lf", &num2);
            result = tan(num2);
            break;

        case 10:
            printf("Enter number: ");
            scanf("%lf", &num2);
            result = log10(num1);
            break;

        default:
            printf("Invalid operation\n");
            break;
    }

    printf("Result: %lf\n", result);

    return 0;
}