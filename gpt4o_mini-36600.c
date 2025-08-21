//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_OPERATIONS 100

typedef enum {
    ADD,
    SUBTRACT,
    MULTIPLY,
    DIVIDE,
    MODULO,
    POWER,
    INVALID
} OperationType;

typedef struct {
    double operand1;
    double operand2;
    OperationType operation;
} ArithmeticOperation;

const char* operationToString(OperationType op) {
    switch(op) {
        case ADD: return "Addition";
        case SUBTRACT: return "Subtraction";
        case MULTIPLY: return "Multiplication";
        case DIVIDE: return "Division";
        case MODULO: return "Modulo";
        case POWER: return "Power";
        default: return "Invalid Operation";
    }
}

OperationType getOperationType(char operator) {
    switch(operator) {
        case '+': return ADD;
        case '-': return SUBTRACT;
        case '*': return MULTIPLY;
        case '/': return DIVIDE;
        case '%': return MODULO;
        case '^': return POWER;
        default: return INVALID;
    }
}

double performOperation(ArithmeticOperation operation) {
    switch(operation.operation) {
        case ADD: return operation.operand1 + operation.operand2;
        case SUBTRACT: return operation.operand1 - operation.operand2;
        case MULTIPLY: return operation.operand1 * operation.operand2;
        case DIVIDE:
            if(operation.operand2 != 0)
                return operation.operand1 / operation.operand2;
            else {
                printf("Error: Division by zero\n");
                exit(EXIT_FAILURE);
            }
        case MODULO:
            if((int)operation.operand2 != 0)
                return (int)operation.operand1 % (int)operation.operand2;
            else {
                printf("Error: Division by zero for modulo operation\n");
                exit(EXIT_FAILURE);
            }
        case POWER: return pow(operation.operand1, operation.operand2);
        default: 
            printf("Error: Invalid operation\n");
            exit(EXIT_FAILURE);
    }
}

void displayOperation(const ArithmeticOperation* operation) {
    printf("Performing: %s of %.2f and %.2f\n", 
           operationToString(operation->operation), 
           operation->operand1, 
           operation->operand2);
}

int main() {
    ArithmeticOperation operations[MAX_OPERATIONS];
    int operationCount = 0;
    char continueInput = 'y';
    
    printf("Welcome to the Genius Arithmetic Program!\n");
    printf("You can perform up to %d arithmetic operations!\n", MAX_OPERATIONS);
    
    while (operationCount < MAX_OPERATIONS && continueInput == 'y') {
        double operand1, operand2;
        char operator;
        
        printf("Enter first operand: ");
        scanf("%lf", &operand1);
        
        printf("Enter an operator (+, -, *, /, %, ^): ");
        scanf(" %c", &operator);
        
        printf("Enter second operand: ");
        scanf("%lf", &operand2);
        
        OperationType opType = getOperationType(operator);
        
        if (opType == INVALID) {
            printf("Error: Invalid operator!\n");
            continue;
        }

        operations[operationCount++] = (ArithmeticOperation){operand1, operand2, opType};
        
        double result = performOperation(operations[operationCount - 1]);
        displayOperation(&operations[operationCount - 1]);
        printf("Result: %.2f\n", result);
        
        if (operationCount < MAX_OPERATIONS) {
            printf("Do you want to perform another operation? (y/n): ");
            scanf(" %c", &continueInput);
        }
    }
    
    printf("\nSummary of operations performed:\n");
    for (int i = 0; i < operationCount; ++i) {
        displayOperation(&operations[i]);
        double result = performOperation(operations[i]);
        printf("Final Result: %.2f\n\n", result);
    }
    
    printf("Thank you for using the Genius Arithmetic Program!\n");
    return 0;
}