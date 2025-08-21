//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int main() {
    char input[100];
    int i = 0;
    double num1, num2, result = 0;
    char operator;

    while (1) {
        printf("Enter an expression or type 'q' to quit: ");
        fgets(input, sizeof(input), stdin);

        if (tolower(input[0]) == 'q') {
            break;
        }

        for (i = 0; input[i]!= '\0'; i++) {
            if (isdigit(input[i])) {
                printf("Invalid character: %c\n", input[i]);
                return 1;
            }
        }

        if (sscanf(input, "%lf %c %lf", &num1, &operator, &num2)!= 3) {
            printf("Invalid expression\n");
            continue;
        }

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
                    printf("Division by zero\n");
                    continue;
                }
                result = num1 / num2;
                break;
            case '^':
                result = pow(num1, num2);
                break;
            default:
                printf("Invalid operator\n");
                continue;
        }

        printf("Result: %.2lf\n", result);
    }

    return 0;
}