//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUM 100000
#define MAX_OPERATIONS 10

typedef struct {
    int num;
    char operation;
} operation_t;

operation_t operations[MAX_OPERATIONS];
int num_operations = 0;

void parse_expression(char *expression);
void evaluate_expression(void);

int main() {
    srand(time(NULL));

    // Generate a random expression
    char expression[100];
    for (int i = 0; i < 100; i++) {
        expression[i] = 'a' + (rand() % 26);
    }

    // Parse the expression
    parse_expression(expression);

    // Evaluate the expression
    evaluate_expression();

    return 0;
}

void parse_expression(char *expression) {
    int i = 0;
    while (expression[i] != '\0') {
        if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || expression[i] == '/') {
            operations[num_operations].operation = expression[i];
            operations[num_operations].num = atoi(expression + i + 1);
            num_operations++;
        } else {
            operations[num_operations].num = atoi(expression + i + 1);
        }
        i++;
    }
}

void evaluate_expression(void) {
    int result = 0;
    for (int i = 0; i < num_operations; i++) {
        switch (operations[i].operation) {
            case '+':
                result += operations[i].num;
                break;
            case '-':
                result -= operations[i].num;
                break;
            case '*':
                result *= operations[i].num;
                break;
            case '/':
                result /= operations[i].num;
                break;
            default:
                break;
        }
    }
    printf("Result: %d\n", result);
}