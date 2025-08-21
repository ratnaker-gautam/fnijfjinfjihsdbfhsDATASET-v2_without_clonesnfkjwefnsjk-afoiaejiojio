//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: energetic
#include <stdio.h>
#include <math.h>

int main()
{
    int choice, num1, num2;
    float result;

    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square root\n");
    printf("6. Exponential\n");
    printf("7. Logarithm\n");
    printf("8. Sin\n");
    printf("9. Cos\n");
    printf("10. Tan\n");
    printf("11. Exit\n");

    do {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter first number: ");
                scanf("%d", &num1);
                printf("Enter second number: ");
                scanf("%d", &num2);
                result = num1 + num2;
                printf("Result: %.2f\n", result);
                break;

            case 2:
                printf("Enter first number: ");
                scanf("%d", &num1);
                printf("Enter second number: ");
                scanf("%d", &num2);
                result = num1 - num2;
                printf("Result: %.2f\n", result);
                break;

            case 3:
                printf("Enter first number: ");
                scanf("%d", &num1);
                printf("Enter second number: ");
                scanf("%d", &num2);
                result = num1 * num2;
                printf("Result: %.2f\n", result);
                break;

            case 4:
                printf("Enter first number: ");
                scanf("%d", &num1);
                printf("Enter second number: ");
                scanf("%d", &num2);
                result = num1 / num2;
                printf("Result: %.2f\n", result);
                break;

            case 5:
                printf("Enter a number: ");
                scanf("%f", &num1);
                result = sqrt(num1);
                printf("Result: %.2f\n", result);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%f", &num1);
                result = pow(num1, 2);
                printf("Result: %.2f\n", result);
                break;

            case 7:
                printf("Enter a number: ");
                scanf("%f", &num1);
                result = log10(num1);
                printf("Result: %.2f\n", result);
                break;

            case 8:
                printf("Enter a number: ");
                scanf("%f", &num1);
                result = sin(num1);
                printf("Result: %.2f\n", result);
                break;

            case 9:
                printf("Enter a number: ");
                scanf("%f", &num1);
                result = cos(num1);
                printf("Result: %.2f\n", result);
                break;

            case 10:
                printf("Enter a number: ");
                scanf("%f", &num1);
                result = tan(num1);
                printf("Result: %.2f\n", result);
                break;

            case 11:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice!= 11);

    return 0;
}