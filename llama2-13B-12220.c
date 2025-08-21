//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

void math_exercise(int *numbers, int size) {
    int i, j, sum = 0, product = 1;
    char op;

    // Generate a random operation
    op = '+';
    do {
        op = (op == '+') ? '-' : '+';
    } while (op == '-');

    // Perform the random operation on the numbers
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (i == j) continue;
            switch (op) {
                case '+':
                    numbers[i] += numbers[j];
                    break;
                case '-':
                    numbers[i] -= numbers[j];
                    break;
                case '*':
                    numbers[i] *= numbers[j];
                    break;
                case '/':
                    numbers[i] /= numbers[j];
                    break;
                default:
                    printf("Invalid operation %c\n", op);
                    exit(1);
            }
        }
    }

    // Print the results
    printf("Magic number: %d\n", numbers[0]);
    for (i = 1; i < size; i++) {
        printf("%d x %d = %d\n", numbers[i - 1], numbers[i], numbers[i] * numbers[i - 1]);
    }
}

int main() {
    int numbers[10];
    int size = sizeof(numbers) / sizeof(numbers[0]);

    // Generate some random numbers
    for (int i = 0; i < size; i++) {
        numbers[i] = rand() % 100;
    }

    // Run the math exercise
    math_exercise(numbers, size);

    return 0;
}