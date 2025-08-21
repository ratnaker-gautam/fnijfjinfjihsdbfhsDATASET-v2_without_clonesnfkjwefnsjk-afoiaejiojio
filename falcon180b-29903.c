//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: ultraprecise
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>

int main()
{
    double num1, num2, result, temp;
    char operator;
    int flag = 0;

    printf("Enter the first number: ");
    scanf("%lf", &num1);

    printf("Enter the second number: ");
    scanf("%lf", &num2);

    printf("Enter the operator (+, -, *, /, ^): ");
    scanf(" %c", &operator);

    switch(operator)
    {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            if(num2 == 0)
            {
                printf("Error! Division by zero is not allowed.\n");
                return 0;
            }
            else
            {
                result = num1 / num2;
            }
            break;
        case '^':
            result = pow(num1, num2);
            break;
        default:
            printf("Error! Invalid operator.\n");
            return 0;
    }

    printf("Result: %.2lf\n", result);

    return 0;
}