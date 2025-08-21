//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000
#define MAX_OPERATIONS 100000

int numbers[MAX_NUMBERS];
int operations[MAX_OPERATIONS];
int num_operations = 0;

void generate_random_number(int *number) {
    int min = 1;
    int max = 100;
    *number = rand() % (max - min + 1) + min;
}

void generate_random_operation(int *operation) {
    int min = 1;
    int max = 4;
    *operation = rand() % (max - min + 1) + min;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        generate_random_number(&numbers[i]);
    }

    for (int i = 0; i < MAX_OPERATIONS; i++) {
        generate_random_operation(&operations[i]);
    }

    int num1, num2, result;
    int operation;

    for (int i = 0; i < MAX_OPERATIONS; i++) {
        operation = operations[i];
        num1 = numbers[num_operations % MAX_NUMBERS];
        num2 = numbers[(num_operations + 1) % MAX_NUMBERS];

        switch (operation) {
            case 1:
                result = num1 + num2;
                break;
            case 2:
                result = num1 - num2;
                break;
            case 3:
                result = num1 * num2;
                break;
            case 4:
                result = num1 / num2;
                break;
            default:
                result = 0;
        }

        printf("Operation %d: %d %c %d = %d\n", i + 1, num1, operation == 1? '+' : operation == 2? '-' : operation == 3? '*' : '/', num2, result);
        num_operations++;
    }

    return 0;
}