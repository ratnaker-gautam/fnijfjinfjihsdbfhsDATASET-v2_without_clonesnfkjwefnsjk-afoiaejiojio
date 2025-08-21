//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_OPERATIONS 100

typedef struct {
    int a;
    int b;
    int result;
} Operation;

int main() {
    int num_operations = 0;
    Operation operations[MAX_OPERATIONS];
    int num_numbers = 0;
    int numbers[MAX_NUMBERS];
    char operation_type;

    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    printf("Enter the number of operations (1-100): ");
    scanf("%d", &num_operations);

    for (int i = 0; i < num_operations; i++) {
        printf("Enter the operation type (+, -, *, /): ");
        scanf(" %c", &operation_type);

        printf("Enter the first number: ");
        scanf("%d", &operations[i].a);

        printf("Enter the second number: ");
        scanf("%d", &operations[i].b);

        switch (operation_type) {
            case '+':
                operations[i].result = operations[i].a + operations[i].b;
                break;
            case '-':
                operations[i].result = operations[i].a - operations[i].b;
                break;
            case '*':
                operations[i].result = operations[i].a * operations[i].b;
                break;
            case '/':
                if (operations[i].b == 0) {
                    printf("Error: Division by zero\n");
                    exit(1);
                }
                operations[i].result = operations[i].a / operations[i].b;
                break;
            default:
                printf("Error: Invalid operation type\n");
                exit(1);
        }
    }

    printf("Operations:\n");
    for (int i = 0; i < num_operations; i++) {
        printf("%d %c %d = %d\n", operations[i].a, operation_type, operations[i].b, operations[i].result);
    }

    return 0;
}