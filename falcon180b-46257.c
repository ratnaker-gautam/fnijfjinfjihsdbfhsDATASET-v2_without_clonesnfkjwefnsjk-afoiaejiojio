//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define E 2.71828182845904523536

void print_result(double result) {
    printf("Result: %.10f\n", result);
}

int main() {
    char input[100];
    double num1, num2, result;
    char operator;

    printf("Welcome to the Retro Scientific Calculator!\n");
    printf("Enter an expression in the format 'num1 operator num2' (e.g. 5 + 7)\n");

    while (1) {
        fgets(input, sizeof(input), stdin);
        if (input[0] == 'q') {
            break;
        }

        // Extract numbers and operator from input
        sscanf(input, "%lf %c %lf", &num1, &operator, &num2);

        // Perform calculation based on operator
        switch (operator) {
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
                if (num2 == 0) {
                    printf("Error: Division by zero\n");
                } else {
                    result = num1 / num2;
                }
                break;
            case '^':
                result = pow(num1, num2);
                break;
            case's':
                result = sin(num1);
                break;
            case 'c':
                result = cos(num1);
                break;
            case 't':
                result = tan(num1);
                break;
            case 'l':
                result = log(num1);
                break;
            case 'n':
                result = num1 * E;
                break;
            default:
                printf("Error: Invalid operator\n");
                continue;
        }

        // Print result
        print_result(result);
    }

    return 0;
}