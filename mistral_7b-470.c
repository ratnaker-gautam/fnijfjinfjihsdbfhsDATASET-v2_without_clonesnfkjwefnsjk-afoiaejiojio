//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT_SIZE 50

void perform_arithmetic_operation(int num1, int num2, char operation) {
    switch (operation) {
        case '+':
            printf("%d + %d = %d\n", num1, num2, num1 + num2);
            break;
        case '-':
            printf("%d - %d = %d\n", num1, num2, num1 - num2);
            break;
        case '*':
            printf("%d * %d = %d\n", num1, num2, num1 * num2);
            break;
        case '/':
            if (num2 != 0) {
                printf("%d / %d = %.2f\n", num1, num2, (float)num1 / (float)num2);
            } else {
                printf("Error: Division by zero is not allowed.\n");
            }
            break;
        case '%':
            printf("%d %% %d = %d\n", num1, num2, num1 % num2);
            break;
        case '^':
            printf("%d ^ %d = %.2f\n", num1, num2, pow((float)num1, (float)num2));
            break;
        default:
            printf("Error: Invalid operation.\n");
    }
}

int main() {
    int num1, num2;
    char operation;
    char input_str[MAX_INPUT_SIZE];

    printf("Enter the first number: ");
    scanf("%d", &num1);
    printf("Enter the second number: ");
    scanf("%d", &num2);
    printf("Enter an operation (+, -, *, /, %, ^): ");
    scanf("%s", input_str);

    operation = input_str[0];

    perform_arithmetic_operation(num1, num2, operation);

    return 0;
}