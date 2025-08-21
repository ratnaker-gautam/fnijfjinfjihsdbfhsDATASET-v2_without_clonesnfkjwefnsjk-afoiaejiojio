//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int n, i, j;
    double x, y, z;
    char op;

    printf("Welcome to the Visionary Arithmetic Calculator!\n");

    while (1) {
        printf("Enter an arithmetic expression in the format: [number1] [operator] [number2]\n");
        scanf("%d %c %d", &n, &op, &i);

        switch (op) {
            case '+':
                x = n + i;
                printf("Result: %d\n", x);
                break;
            case '-':
                x = n - i;
                printf("Result: %d\n", x);
                break;
            case '*':
                x = n * i;
                printf("Result: %d\n", x);
                break;
            case '/':
                if (i == 0) {
                    printf("Error: Division by zero!\n");
                } else {
                    x = n / i;
                    printf("Result: %d\n", x);
                }
                break;
            case '^':
                x = pow(n, i);
                printf("Result: %lf\n", x);
                break;
            case's':
                printf("Square of %d is %d\n", n, n*n);
                break;
            case 'c':
                printf("Cube of %d is %d\n", n, n*n*n);
                break;
            default:
                printf("Invalid operator!\n");
        }

        printf("\nDo you want to continue? (y/n): ");
        scanf("%s", &op);

        if (op == 'n' || op == 'N') {
            break;
        }
    }

    return 0;
}