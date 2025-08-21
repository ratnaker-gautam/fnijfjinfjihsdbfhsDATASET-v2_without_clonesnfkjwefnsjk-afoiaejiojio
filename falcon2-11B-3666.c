//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: standalone
#include <stdio.h>
#include <math.h>

int main()
{
    double num1, num2, result;
    char operation;

    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);

    printf("Enter operation (+, -, *, /, ^): ");
    scanf(" %c", &operation);

    switch (operation)
    {
        case '+':
            result = num1 + num2;
            printf("Result: %.2lf\n", result);
            break;
        case '-':
            result = num1 - num2;
            printf("Result: %.2lf\n", result);
            break;
        case '*':
            result = num1 * num2;
            printf("Result: %.2lf\n", result);
            break;
        case '/':
            if (num2 == 0)
            {
                printf("Error: Division by zero\n");
            }
            else
            {
                result = num1 / num2;
                printf("Result: %.2lf\n", result);
            }
            break;
        case '^':
            result = pow(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        default:
            printf("Error: Invalid operation\n");
            break;
    }

    return 0;
}