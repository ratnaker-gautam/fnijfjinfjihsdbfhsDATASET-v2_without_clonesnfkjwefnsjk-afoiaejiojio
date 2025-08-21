//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu()
{
    printf("\n\t--- Scientific Calculator ---\n");
    printf("1. Basic Operations (+, -, *, /)\n");
    printf("2. Exponentiations (^)\n");
    printf("3. Square Roots (\sqrt)\n");
    printf("4. Logarithms (log, log10)\n");
    printf("5. Trigonometric Functions (sin, cos, tan)\n");
    printf("Enter your choice: ");
}

double calculate(double num1, double num2, char operator)
{
    switch (operator)
    {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            return num1 / num2;
        case '^':
            return pow(num1, num2);
        case '√':
            return sqrt(num1);
        case 'log':
            return log(num1);
        case 'log10':
            return log10(num1);
        case 'sin':
            return sin(num1);
        case 'cos':
            return cos(num1);
        case 'tan':
            return tan(num1);
        default:
            return -1;
    }
}

int main()
{
    double num1, num2;
    char operator;

    displayMenu();
    scanf("%d", &operator);

    switch (operator)
    {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("The result is: %.2lf\n", calculate(num1, num2, operator));
            break;
        case 2:
            printf("Enter a number and an exponent: ");
            scanf("%lf %lf", &num1, &num2);
            printf("The result is: %.2lf\n", calculate(num1, num2, operator));
            break;
        case 3:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("The result is: %.2lf\n", calculate(num1, 0, operator));
            break;
        case 4:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("The result is: %.2lf\n", calculate(num1, 0, operator));
            break;
        case 5:
            printf("Enter an angle: ");
            scanf("%lf", &num1);
            printf("The result is: %.2lf\n", calculate(num1, 0, operator));
            break;
        default:
            printf("Invalid input.\n");
    }

    return 0;
}