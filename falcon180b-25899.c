//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: future-proof
#include <stdio.h>
#include <math.h>

#define PI 3.1415926535897932384626

int main()
{
    float num1, num2, result;
    char operator;

    printf("Enter an operator (+, -, *, /): ");
    scanf("%c", &operator);

    printf("Enter two numbers: ");
    scanf("%f %f", &num1, &num2);

    switch(operator)
    {
        case '+':
            result = num1 + num2;
            printf("%.2f + %.2f = %.2f\n", num1, num2, result);
            break;

        case '-':
            result = num1 - num2;
            printf("%.2f - %.2f = %.2f\n", num1, num2, result);
            break;

        case '*':
            result = num1 * num2;
            printf("%.2f * %.2f = %.2f\n", num1, num2, result);
            break;

        case '/':
            if(num2 == 0)
            {
                printf("Division by zero is not allowed.\n");
            }
            else
            {
                result = num1 / num2;
                printf("%.2f / %.2f = %.2f\n", num1, num2, result);
            }
            break;

        case '^':
            result = pow(num1, num2);
            printf("%.2f ^ %.2f = %.2f\n", num1, num2, result);
            break;

        case's':
            printf("Square root of %.2f = %.2f\n", num1, sqrt(num1));
            break;

        case 'c':
            printf("Square of %.2f = %.2f\n", num1, num1 * num1);
            break;

        default:
            printf("Invalid operator.\n");
    }

    return 0;
}