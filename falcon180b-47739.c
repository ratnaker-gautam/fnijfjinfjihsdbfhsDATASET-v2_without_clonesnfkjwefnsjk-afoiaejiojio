//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int num1, num2, choice;
    double result;

    printf("Enter two numbers: ");
    scanf("%d %d", &num1, &num2);

    printf("\nEnter your choice:\n");
    printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Square root\n6. Power\n7. Absolute value\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            result = num1 + num2;
            printf("\nThe result is: %.2f\n", result);
            break;
        case 2:
            result = num1 - num2;
            printf("\nThe result is: %.2f\n", result);
            break;
        case 3:
            result = num1 * num2;
            printf("\nThe result is: %.2f\n", result);
            break;
        case 4:
            if (num2 == 0) {
                printf("\nDivision by zero is not allowed.\n");
            } else {
                result = num1 / num2;
                printf("\nThe result is: %.2f\n", result);
            }
            break;
        case 5:
            if (num1 >= 0) {
                result = sqrt(num1);
            } else {
                printf("\nSquare root of negative number is not allowed.\n");
            }
            printf("\nThe result is: %.2f\n", result);
            break;
        case 6:
            result = pow(num1, num2);
            printf("\nThe result is: %.2f\n", result);
            break;
        case 7:
            result = fabs(num1);
            printf("\nThe result is: %.2f\n", result);
            break;
        default:
            printf("\nInvalid choice. Please try again.\n");
    }

    return 0;
}