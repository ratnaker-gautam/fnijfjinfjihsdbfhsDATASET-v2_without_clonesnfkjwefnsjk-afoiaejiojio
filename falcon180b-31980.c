//Falcon-180B DATASET v1.0 Category: Educational ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_OPERATIONS 100
#define MAX_NUMBERS 100

int main() {
    int num_operations = 0;
    int num_numbers = 0;
    double numbers[MAX_NUMBERS];
    char operations[MAX_OPERATIONS];
    char input[100];
    int i, j;

    printf("Welcome to the Calculator!\n");
    printf("Type 'number' followed by a number to store a number.\n");
    printf("Type 'operation' followed by an operation to store an operation.\n");
    printf("Type 'calculate' to perform the calculation.\n");

    while (1) {
        printf("> ");
        fgets(input, 100, stdin);

        if (strncmp(input, "number", 6) == 0) {
            sscanf(input, "number %lf", &numbers[num_numbers]);
            num_numbers++;
        } else if (strncmp(input, "operation", 8) == 0) {
            sscanf(input, "operation %s", operations[num_operations]);
            num_operations++;
        } else if (strncmp(input, "calculate", 9) == 0) {
            break;
        }
    }

    printf("Performing calculation...\n");
    for (i = 0; i < num_operations; i++) {
        for (j = 0; j < num_numbers - 1; j++) {
            if (operations[i] == '+') {
                numbers[j] += numbers[j + 1];
            } else if (operations[i] == '-') {
                numbers[j] -= numbers[j + 1];
            } else if (operations[i] == '*') {
                numbers[j] *= numbers[j + 1];
            } else if (operations[i] == '/') {
                numbers[j] /= numbers[j + 1];
            }
        }
    }

    printf("Result: %lf\n", numbers[0]);

    return 0;
}