//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100
#define NUM_OPERATIONS 50

typedef enum {
    ADDITION,
    SUBTRACTION,
    MULTIPLICATION,
    DIVISION,
    MODULUS
} Operation;

void printOperation(Operation op, int a, int b, int result) {
    switch (op) {
        case ADDITION:
            printf("%d + %d = %d\n", a, b, result);
            break;
        case SUBTRACTION:
            printf("%d - %d = %d\n", a, b, result);
            break;
        case MULTIPLICATION:
            printf("%d * %d = %d\n", a, b, result);
            break;
        case DIVISION:
            if (b != 0) {
                printf("%d / %d = %d\n", a, b, result);
            } else {
                printf("Division by zero is undefined for %d / %d\n", a, b);
            }
            break;
        case MODULUS:
            if (b != 0) {
                printf("%d %% %d = %d\n", a, b, result);
            } else {
                printf("Modulus by zero is undefined for %d %% %d\n", a, b);
            }
            break;
    }
}

int performOperation(Operation op, int a, int b) {
    switch (op) {
        case ADDITION:
            return a + b;
        case SUBTRACTION:
            return a - b;
        case MULTIPLICATION:
            return a * b;
        case DIVISION:
            return (b != 0) ? a / b : 0;
        case MODULUS:
            return (b != 0) ? a % b : 0;
        default:
            return 0;
    }
}

Operation getRandomOperation() {
    return rand() % 5; // Random int from 0 to 4
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Random Arithmetic Operations Program!\n");
    printf("We will perform a series of operations for you.\n\n");

    int result;
    for (int i = 0; i < NUM_OPERATIONS; i++) {
        int num1 = rand() % MAX_NUM; // Random number between 0 and MAX_NUM
        int num2 = rand() % MAX_NUM; // Random number between 0 and MAX_NUM
        Operation operation = getRandomOperation();

        result = performOperation(operation, num1, num2);
        printOperation(operation, num1, num2, result);
    }
    
    printf("\nAll operations completed! Thank you for using our program.\n");
    
    return 0;
}