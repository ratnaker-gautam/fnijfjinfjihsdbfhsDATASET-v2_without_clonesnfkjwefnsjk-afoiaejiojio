//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_OPERANDS 100

typedef enum {
    ADD,
    SUBTRACT,
    MULTIPLY,
    DIVIDE
} Operation;

typedef struct {
    int value;
    int index;
} Operand;

Operand operands[MAX_OPERANDS];
int num_operands;

void push_operand(int value) {
    if (num_operands >= MAX_OPERANDS) {
        printf("Error: operand stack is full.\n");
        exit(1);
    }
    operands[num_operands].value = value;
    operands[num_operands].index = num_operands;
    num_operands++;
}

int pop_operand() {
    if (num_operands == 0) {
        printf("Error: operand stack is empty.\n");
        exit(1);
    }
    int value = operands[num_operands - 1].value;
    num_operands--;
    return value;
}

void perform_operation(Operation op) {
    int b = pop_operand();
    int a = pop_operand();

    switch (op) {
        case ADD:
            push_operand(a + b);
            break;
        case SUBTRACT:
            push_operand(a - b);
            break;
        case MULTIPLY:
            push_operand(a * b);
            break;
        case DIVIDE:
            if (b == 0) {
                printf("Error: division by zero.\n");
                exit(1);
            }
            push_operand(a / b);
            break;
    }
}

void print_operand_stack() {
    printf("Operand stack:\n");
    for (int i = 0; i < num_operands; i++) {
        printf("%d ", operands[i].value);
    }
    printf("\n");
}

int main() {
    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Push an operand onto the stack.\n");
        printf("2. Pop an operand from the stack.\n");
        printf("3. Perform an arithmetic operation.\n");
        printf("4. Print the operand stack.\n");
        printf("5. Exit.\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int value;
                printf("Enter the value to push: ");
                scanf("%d", &value);
                push_operand(value);
                break;
            case 2:
                pop_operand();
                break;
            case 3:
                int op;
                printf("Enter the operation to perform (1=ADD, 2=SUBTRACT, 3=MULTIPLY, 4=DIVIDE): ");
                scanf("%d", &op);
                perform_operation((Operation)op);
                break;
            case 4:
                print_operand_stack();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (true);

    return 0;
}