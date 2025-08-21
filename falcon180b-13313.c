//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_OPERATION_NUMBER 100
#define MAX_OPERAND_NUMBER 100

typedef struct {
    char *operand;
    int operand_number;
} Operand;

typedef struct {
    char *operation;
    int operation_number;
} Operation;

Operand operands[MAX_OPERAND_NUMBER];
Operation operations[MAX_OPERATION_NUMBER];

int operand_number = 0;
int operation_number = 0;

void add_operand(char *operand) {
    if (operand_number >= MAX_OPERAND_NUMBER) {
        printf("Error: Maximum number of operands reached.\n");
        exit(1);
    }
    operands[operand_number].operand = operand;
    operands[operand_number].operand_number = operand_number;
    operand_number++;
}

void add_operation(char *operation) {
    if (operation_number >= MAX_OPERATION_NUMBER) {
        printf("Error: Maximum number of operations reached.\n");
        exit(1);
    }
    operations[operation_number].operation = operation;
    operations[operation_number].operation_number = operation_number;
    operation_number++;
}

int evaluate_expression(int current_operand_number) {
    int result = 0;
    char *operand1 = operands[current_operand_number - 1].operand;
    char *operand2 = operands[current_operand_number].operand;
    int operand1_number = operands[current_operand_number - 1].operand_number;
    int operand2_number = operands[current_operand_number].operand_number;
    switch (operations[current_operand_number - 1].operation_number) {
        case 1:
            result = atoi(operand1) + atoi(operand2);
            break;
        case 2:
            result = atoi(operand1) - atoi(operand2);
            break;
        case 3:
            result = atoi(operand1) * atoi(operand2);
            break;
        case 4:
            result = atoi(operand1) / atoi(operand2);
            break;
        default:
            printf("Error: Invalid operation.\n");
            exit(1);
    }
    return result;
}

int main() {
    add_operand("3");
    add_operand("4");
    add_operation("+");
    int result = evaluate_expression(2);
    printf("%d\n", result);
    return 0;
}