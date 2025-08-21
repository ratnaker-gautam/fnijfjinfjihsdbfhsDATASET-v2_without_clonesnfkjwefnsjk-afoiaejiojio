//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int num1;
    int num2;
    int result;
} ArithmeticOperation;

void add(int *num1, int *num2, int *result) {
    *result = *num1 + *num2;
}

void subtract(int *num1, int *num2, int *result) {
    *result = *num1 - *num2;
}

void multiply(int *num1, int *num2, int *result) {
    *result = *num1 * *num2;
}

void divide(int *num1, int *num2, int *result) {
    if (*num2 != 0) {
        *result = *num1 / *num2;
    } else {
        printf("Error: Division by zero\n");
        exit(1);
    }
}

ArithmeticOperation operations[4] = {
    {.num1 = 5, .num2 = 3, .result = 0},
    {.num1 = 10, .num2 = 2, .result = 0},
    {.num1 = 15, .num2 = 3, .result = 0},
    {.num1 = 20, .num2 = 5, .result = 0}
};

int main() {
    int i;

    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                add(&operations[i].num1, &operations[i].num2, &operations[i].result);
                break;
            case 1:
                subtract(&operations[i].num1, &operations[i].num2, &operations[i].result);
                break;
            case 2:
                multiply(&operations[i].num1, &operations[i].num2, &operations[i].result);
                break;
            case 3:
                divide(&operations[i].num1, &operations[i].num2, &operations[i].result);
                break;
        }

        printf("Operation %d: num1 = %d, num2 = %d, result = %d\n", i + 1, operations[i].num1, operations[i].num2, operations[i].result);
    }

    return 0;
}