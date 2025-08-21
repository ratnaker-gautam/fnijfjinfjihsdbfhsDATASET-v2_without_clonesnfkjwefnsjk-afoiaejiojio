//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_OPERATIONS 100
#define MAX_INPUT_SIZE 50

typedef struct {
    char operation;
    double operand1;
    double operand2;
} MathOperation;

void add(MathOperation op);
void subtract(MathOperation op);
void multiply(MathOperation op);
void divide(MathOperation op);
void power(MathOperation op);
void squareRoot(MathOperation op);
void initializeOperation(MathOperation *op);
void printMenu();
int getValidOperation();

int main() {
    MathOperation operations[MAX_OPERATIONS];
    int opCount = 0;

    printf("Welcome to the Scalable Math Operations Program!\n");
    while (1) {
        printMenu();
        int choice = getValidOperation();

        if (choice == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        MathOperation op;
        initializeOperation(&op);

        switch (choice) {
            case 1:
                op.operation = '+';
                break;
            case 2:
                op.operation = '-';
                break;
            case 3:
                op.operation = '*';
                break;
            case 4:
                op.operation = '/';
                break;
            case 5:
                op.operation = '^';
                break;
            case 6:
                op.operation = 's';
                break;
            default:
                printf("Invalid operation choice!\n");
                continue;
        }

        if (op.operation != 's') {
            printf("Enter first operand: ");
            scanf("%lf", &op.operand1);
            printf("Enter second operand: ");
            scanf("%lf", &op.operand2);
        } else {
            printf("Enter operand for square root: ");
            scanf("%lf", &op.operand1);
        }

        operations[opCount++] = op;

        switch (op.operation) {
            case '+':
                add(op);
                break;
            case '-':
                subtract(op);
                break;
            case '*':
                multiply(op);
                break;
            case '/':
                divide(op);
                break;
            case '^':
                power(op);
                break;
            case 's':
                squareRoot(op);
                break;
        }

        printf("\nCurrent operations performed: %d\n", opCount);
    }
    
    return 0;
}

void add(MathOperation op) {
    printf("Result: %.2f + %.2f = %.2f\n", op.operand1, op.operand2, op.operand1 + op.operand2);
}

void subtract(MathOperation op) {
    printf("Result: %.2f - %.2f = %.2f\n", op.operand1, op.operand2, op.operand1 - op.operand2);
}

void multiply(MathOperation op) {
    printf("Result: %.2f * %.2f = %.2f\n", op.operand1, op.operand2, op.operand1 * op.operand2);
}

void divide(MathOperation op) {
    if (op.operand2 != 0) {
        printf("Result: %.2f / %.2f = %.2f\n", op.operand1, op.operand2, op.operand1 / op.operand2);
    } else {
        printf("Error: Division by zero!\n");
    }
}

void power(MathOperation op) {
    printf("Result: %.2f ^ %.2f = %.2f\n", op.operand1, op.operand2, pow(op.operand1, op.operand2));
}

void squareRoot(MathOperation op) {
    if (op.operand1 >= 0) {
        printf("Result: sqrt(%.2f) = %.2f\n", op.operand1, sqrt(op.operand1));
    } else {
        printf("Error: Cannot calculate the square root of a negative number!\n");
    }
}

void initializeOperation(MathOperation *op) {
    op->operation = ' ';
    op->operand1 = 0.0;
    op->operand2 = 0.0;
}

void printMenu() {
    printf("\nSelect an operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (s)\n");
    printf("0. Exit\n");
    printf("Your choice: ");
}

int getValidOperation() {
    int choice;
    char input[MAX_INPUT_SIZE];
    while (1) {
        fgets(input, MAX_INPUT_SIZE, stdin);
        if (sscanf(input, "%d", &choice) == 1 && (choice >= 0 && choice <= 6)) {
            break;
        } else {
            printf("Invalid input. Please select a valid operation: ");
        }
    }
    return choice;
}