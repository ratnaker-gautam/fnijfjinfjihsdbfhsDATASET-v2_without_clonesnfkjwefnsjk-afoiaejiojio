//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Calculator {
    int input;
    int result;
    char operation;
};

void print_menu() {
    printf("-------------------------------\n");
    printf("--- Welcome to Scientific Calculator ---\n");
    printf("-------------------------------\n");
    printf("Select operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/) \n");
    printf("5. Power (^)\n");
    printf("6. Square Root (√)\n");
    printf("7. Exit\n");
    printf("-------------------------------\n");
}

void perform_operation(struct Calculator *calc) {
    switch (calc->operation) {
        case '+':
            calc->result = calc->input + calc->result;
            break;
        case '-':
            calc->result = calc->input - calc->result;
            break;
        case '*':
            calc->result = calc->input * calc->result;
            break;
        case '/':
            calc->result = calc->input / calc->result;
            break;
        case '^':
            calc->result = pow(calc->input, calc->result);
            break;
        case '√':
            calc->result = sqrt(calc->input);
            break;
        default:
            printf("Invalid operation!\n");
            break;
    }
}

int main() {
    struct Calculator calc = {0};
    int choice;
    char operation;

    print_menu();
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 7) {
        printf("Exiting...\n");
        return 0;
    }

    printf("Enter input: ");
    scanf("%d", &calc.input);

    switch (choice) {
        case 1:
            operation = '+';
            break;
        case 2:
            operation = '-';
            break;
        case 3:
            operation = '*';
            break;
        case 4:
            operation = '/';
            break;
        case 5:
            operation = '^';
            break;
        case 6:
            operation = '√';
            break;
        default:
            printf("Invalid choice!\n");
            return 1;
    }

    calc.operation = operation;
    perform_operation(&calc);
    printf("Result: %d\n", calc.result);

    return 0;
}