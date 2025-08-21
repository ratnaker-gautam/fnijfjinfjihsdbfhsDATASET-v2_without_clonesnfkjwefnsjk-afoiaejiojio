//LLAMA2-13B DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100
#define MAX_OPERATIONS 5

typedef struct {
    char operation;
    int num1, num2;
} operation_t;

operation_t operations[MAX_OPERATIONS];
int current_operation = 0;

void clear_screen() {
    system("clear");
}

void print_menu() {
    printf("Welcome to the Calm Calculator!\n");
    printf("1. Add\n2. Subtract\n3. Multiply\n4. Divide\n5. Exit\n");
}

void handle_input(char input) {
    switch (input) {
        case '1':
            operations[current_operation].operation = '+';
            break;
        case '2':
            operations[current_operation].operation = '-';
            break;
        case '3':
            operations[current_operation].operation = '*';
            break;
        case '4':
            operations[current_operation].operation = '/';
            break;
        case '5':
            exit(0);
            break;
        default:
            printf("Invalid input. Please enter a valid number or operation.\n");
            break;
    }
    current_operation++;
    if (current_operation >= MAX_OPERATIONS) {
        current_operation = 0;
    }
}

void handle_operation() {
    int result = 0;
    switch (operations[current_operation].operation) {
        case '+':
            result = operations[current_operation - 1].num1 + operations[current_operation].num2;
            break;
        case '-':
            result = operations[current_operation - 1].num1 - operations[current_operation].num2;
            break;
        case '*':
            result = operations[current_operation - 1].num1 * operations[current_operation].num2;
            break;
        case '/':
            result = operations[current_operation - 1].num1 / operations[current_operation].num2;
            break;
        default:
            printf("Invalid operation. Please enter a valid number or operation.\n");
            break;
    }
    printf("Result: %d\n", result);
    current_operation++;
    if (current_operation >= MAX_OPERATIONS) {
        current_operation = 0;
    }
}

int main() {
    srand(time(NULL));
    clear_screen();
    print_menu();
    while (1) {
        char input = getchar();
        handle_input(input);
    }
    return 0;
}