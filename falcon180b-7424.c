//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    double num1, num2, result;
    char operator;
    int choice;

    do
    {
        printf("Choose an operation:\n");
        printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Square root\n6. Power\n7. Factorial\n8. Exit\n");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                result = num1 + num2;
                printf("Result: %lf\n", result);
                break;

            case 2:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                result = num1 - num2;
                printf("Result: %lf\n", result);
                break;

            case 3:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                result = num1 * num2;
                printf("Result: %lf\n", result);
                break;

            case 4:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                if(num2 == 0)
                {
                    printf("Error! Division by zero.\n");
                }
                else
                {
                    result = num1 / num2;
                    printf("Result: %lf\n", result);
                }
                break;

            case 5:
                printf("Enter a number:\n");
                scanf("%lf", &num1);
                result = sqrt(num1);
                printf("Result: %lf\n", result);
                break;

            case 6:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                result = pow(num1, num2);
                printf("Result: %lf\n", result);
                break;

            case 7:
                printf("Enter a number:\n");
                scanf("%d", &num1);
                result = tgamma(num1);
                printf("Result: %lf\n", result);
                break;

            case 8:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    }
    while(choice!= 8);

    return 0;
}