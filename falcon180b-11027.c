//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int main() {
    char input[100];
    double num1, num2, result = 0;
    int choice;

    do {
        printf("Enter expression: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0)
            continue;

        for (int i = 0; input[i]!= '\0'; i++) {
            if (!isdigit(input[i]) && input[i]!= '.' && input[i]!= '+' && input[i]!= '-' && input[i]!= '*' && input[i]!= '/' && input[i]!= '^') {
                printf("Invalid input.\n");
                break;
            }
        }

        if (input[0] == '+' || input[0] == '-' || input[0] == '*' || input[0] == '/' || input[0] == '^') {
            printf("Missing operand.\n");
            continue;
        }

        num1 = strtod(input, &input);

        while (*input!= '\0') {
            switch (*input) {
                case '+':
                    result += num1;
                    num1 = strtod(input + 1, &input);
                    break;
                case '-':
                    result -= num1;
                    num1 = strtod(input + 1, &input);
                    break;
                case '*':
                    result *= num1;
                    num1 = strtod(input + 1, &input);
                    break;
                case '/':
                    if (num1 == 0) {
                        printf("Division by zero.\n");
                        break;
                    }
                    result /= num1;
                    num1 = strtod(input + 1, &input);
                    break;
                case '^':
                    result = pow(num1, num1 = strtod(input + 1, &input));
                    break;
            }
        }

        printf("Result: %lf\n", result);

    } while (1);

    return 0;
}