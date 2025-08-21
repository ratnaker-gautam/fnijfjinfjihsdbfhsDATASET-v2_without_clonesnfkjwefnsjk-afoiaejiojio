//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double num1, num2;
    char op;
    printf("Welcome to the Super Scientific Calculator!\n");
    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Enter an operator (+, -, *, /, ^, sin, cos, tan): ");
    scanf(" %c", &op);

    switch (op) {
        case '+':
            printf("Result: %.2lf\n", num1 + num2);
            break;
        case '-':
            printf("Result: %.2lf\n", num1 - num2);
            break;
        case '*':
            printf("Result: %.2lf\n", num1 * num2);
            break;
        case '/':
            if (num2 == 0) {
                printf("Error: Division by zero.\n");
            } else {
                printf("Result: %.2lf\n", num1 / num2);
            }
            break;
        case '^':
            printf("Result: %.2lf\n", pow(num1, num2));
            break;
        case 's':
        case 'S':
            printf("Result: %.2lf\n", sin(num1));
            break;
        case 'c':
        case 'C':
            printf("Result: %.2lf\n", cos(num1));
            break;
        case 't':
        case 'T':
            printf("Result: %.2lf\n", tan(num1));
            break;
        default:
            printf("Invalid operator.\n");
    }

    printf("Thanks for using the Super Scientific Calculator!\n");
    return 0;
}