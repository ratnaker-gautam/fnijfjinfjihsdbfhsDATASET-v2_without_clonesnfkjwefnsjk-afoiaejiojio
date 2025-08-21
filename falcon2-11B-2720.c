//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
#include <stdio.h>
#include <math.h>

int main() {
    int choice, num1, num2;
    double result;

    printf("Welcome to the C Scientific Calculator!\n");
    printf("Please choose an operation: \n1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Exponentiation\n6. Modulus\n7. Square Root\n8. Quit\n");

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = num1 + num2;
            printf("The result of addition is: %.2lf\n", result);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = num1 - num2;
            printf("The result of subtraction is: %.2lf\n", result);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = num1 * num2;
            printf("The result of multiplication is: %.2lf\n", result);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            if (num2 == 0) {
                printf("Cannot divide by zero!\n");
            } else {
                result = num1 / num2;
                printf("The result of division is: %.2lf\n", result);
            }
            break;
        case 5:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = pow(num1, num2);
            printf("The result of exponentiation is: %.2lf\n", result);
            break;
        case 6:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = num1 % num2;
            printf("The result of modulus is: %d\n", result);
            break;
        case 7:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = sqrt(num1);
            printf("The square root of %.2lf is: %.2lf\n", num1, result);
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }

    printf("Thank you for using the C Scientific Calculator! Press any key to exit.\n");
    getchar();

    return 0;
}