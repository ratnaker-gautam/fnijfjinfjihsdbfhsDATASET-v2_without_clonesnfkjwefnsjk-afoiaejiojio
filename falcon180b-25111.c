//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_OPERATIONS 1000

int numbers[MAX_NUMBERS];
int operations[MAX_OPERATIONS];
int num_operations;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }
    num_operations = 0;
}

int generate_operation() {
    int op = rand() % 4;
    switch (op) {
        case 0:
            return numbers[rand() % MAX_NUMBERS] + numbers[rand() % MAX_NUMBERS];
        case 1:
            return numbers[rand() % MAX_NUMBERS] - numbers[rand() % MAX_NUMBERS];
        case 2:
            return numbers[rand() % MAX_NUMBERS] * numbers[rand() % MAX_NUMBERS];
        case 3:
            return numbers[rand() % MAX_NUMBERS] / numbers[rand() % MAX_NUMBERS];
        default:
            return -1;
    }
}

void perform_operation(int operation) {
    int result = 0;
    switch (operation % 4) {
        case 0:
            result = numbers[operation / 4] + numbers[operation / 4 + 1];
            break;
        case 1:
            result = numbers[operation / 4] - numbers[operation / 4 + 1];
            break;
        case 2:
            result = numbers[operation / 4] * numbers[operation / 4 + 1];
            break;
        case 3:
            result = numbers[operation / 4] / numbers[operation / 4 + 1];
            break;
    }
    printf("Performing operation %d: %d %c %d = %d\n", num_operations, numbers[operation / 4], "ABCDEFGHIJKLMNOPQRSTUVWXYZ"[operation % 26], numbers[operation / 4 + 1], result);
    numbers[operation / 4] = result;
    num_operations++;
}

int main() {
    init();
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        int operation = generate_operation();
        if (operation!= -1) {
            perform_operation(operation);
        }
    }
    return 0;
}