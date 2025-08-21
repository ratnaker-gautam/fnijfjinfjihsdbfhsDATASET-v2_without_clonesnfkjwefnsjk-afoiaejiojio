//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OPERATIONS 10
#define MAX_NUMBER_OF_OPERATIONS 10

typedef enum {
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    POW,
    SIN,
    COS,
    TAN
} operation_t;

typedef struct {
    int num1;
    int num2;
    operation_t operation;
} operation_struct_t;

int main() {
    int num1 = 0, num2 = 0;
    operation_struct_t operation = {0, 0, ADD};

    do {
        printf("Enter the first number: ");
        scanf("%d", &num1);

        printf("Enter the second number: ");
        scanf("%d", &num2);

        printf("Enter the operation (+, -, *, /, %., Pow, Sin, Cos, Tan): ");
        scanf("%c", &operation.operation);

        switch (operation.operation) {
            case ADD:
                operation.num1 = num1 + num2;
                break;
            case SUB:
                operation.num1 = num1 - num2;
                break;
            case MUL:
                operation.num1 = num1 * num2;
                break;
            case DIV:
                if (num2 == 0) {
                    printf("Error: division by zero\n");
                    break;
                }
                operation.num1 = num1 / num2;
                break;
            case MOD:
                operation.num1 = num1 % num2;
                break;
            case POW:
                operation.num1 = pow(num1, num2);
                break;
            case SIN:
                operation.num1 = sin(num1 * num2);
                break;
            case COS:
                operation.num1 = cos(num1 * num2);
                break;
            case TAN:
                operation.num1 = tan(num1 * num2);
                break;
            default:
                printf("Invalid operation\n");
                break;
        }

        printf("Result: %d\n", operation.num1);
    } while (operation.operation != ADD && operation.operation != SUB);

    return 0;
}