//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main() {
    char input[100];
    int i, j, num1, num2, result, choice;
    float num3, num4;

    printf("Welcome to the Sherlock Holmes Scientific Calculator!\n");
    printf("Please enter your choice of operation:\n");
    printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Square root\n6. Power\n7. Factorial\n8. Exit\n");

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Addition\n");
            printf("Enter two integers: ");
            scanf("%d %d", &num1, &num2);
            result = num1 + num2;
            printf("Result: %d\n", result);
            break;
        case 2:
            printf("Subtraction\n");
            printf("Enter two integers: ");
            scanf("%d %d", &num1, &num2);
            result = num1 - num2;
            printf("Result: %d\n", result);
            break;
        case 3:
            printf("Multiplication\n");
            printf("Enter two integers: ");
            scanf("%d %d", &num1, &num2);
            result = num1 * num2;
            printf("Result: %d\n", result);
            break;
        case 4:
            printf("Division\n");
            printf("Enter two integers: ");
            scanf("%d %d", &num1, &num2);
            if(num2 == 0) {
                printf("Error: Division by zero is not allowed!\n");
            } else {
                result = num1 / num2;
                printf("Result: %d\n", result);
            }
            break;
        case 5:
            printf("Square root\n");
            printf("Enter a non-negative integer: ");
            scanf("%d", &num1);
            if(num1 < 0) {
                printf("Error: Square root of negative numbers is not allowed!\n");
            } else {
                result = sqrt(num1);
                printf("Result: %.2f\n", result);
            }
            break;
        case 6:
            printf("Power\n");
            printf("Enter two integers: ");
            scanf("%d %d", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %.2f\n", result);
            break;
        case 7:
            printf("Factorial\n");
            printf("Enter a non-negative integer: ");
            scanf("%d", &num1);
            if(num1 < 0) {
                printf("Error: Factorial of negative numbers is not allowed!\n");
            } else {
                result = 1;
                for(i = 1; i <= num1; i++) {
                    result *= i;
                }
                printf("Result: %d\n", result);
            }
            break;
        case 8:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}