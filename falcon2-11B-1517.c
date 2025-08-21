//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

int main()
{
    double num1, num2, result;

    printf("Enter first number: ");
    scanf("%lf", &num1);

    printf("Enter second number: ");
    scanf("%lf", &num2);

    switch (getchar()) // Get operator
    {
        case '+':
            result = num1 + num2;
            printf("Result: %lf\n", result);
            break;
        case '-':
            result = num1 - num2;
            printf("Result: %lf\n", result);
            break;
        case '*':
            result = num1 * num2;
            printf("Result: %lf\n", result);
            break;
        case '/':
            result = num1 / num2;
            printf("Result: %lf\n", result);
            break;
        case '^':
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;
        case'sin':
            result = sin(num1);
            printf("sin(%lf) = %lf\n", num1, result);
            break;
        case 'cos':
            result = cos(num1);
            printf("cos(%lf) = %lf\n", num1, result);
            break;
        case 'tan':
            result = tan(num1);
            printf("tan(%lf) = %lf\n", num1, result);
            break;
        case 'log':
            result = log(num1);
            printf("log(%lf) = %lf\n", num1, result);
            break;
        case'sqrt':
            result = sqrt(num1);
            printf("sqrt(%lf) = %lf\n", num1, result);
            break;
        case 'pi':
            result = M_PI;
            printf("pi = %lf\n", result);
            break;
        default:
            printf("Invalid operator\n");
            break;
    }

    return 0;
}