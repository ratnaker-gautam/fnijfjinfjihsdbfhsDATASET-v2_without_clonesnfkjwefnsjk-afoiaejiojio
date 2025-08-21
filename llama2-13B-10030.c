//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OPERATIONS 10
#define MAX_NUMBER_OF_VARIABLES 5

typedef struct {
    char name[20];
    double value;
} variable_t;

typedef struct {
    char op[20];
    variable_t a, b;
} operation_t;

variable_t variables[MAX_NUMBER_OF_VARIABLES];
operation_t operations[MAX_OPERATIONS];

int main() {
    int i, j, k;

    // Initialize variables
    for (i = 0; i < MAX_NUMBER_OF_VARIABLES; i++) {
        sprintf(variables[i].name, "x%d", i);
        variables[i].value = 0.0;
    }

    // Initialize operations
    for (j = 0; j < MAX_OPERATIONS; j++) {
        sprintf(operations[j].op, "%c%c", j % 2 ? '+' : '-', j % 2 ? ' ' : '\0');
        operations[j].a.name[0] = 'a';
        operations[j].b.name[0] = 'b';
    }

    // Read operations from the user
    while (1) {
        printf("Enter operation (%c%c): ", operations[0].op[0], operations[0].op[1]);
        scanf("%s", operations[0].op);
        if (strcmp(operations[0].op, "quit") == 0) {
            break;
        }

        // Parse operation
        if (sscanf(operations[0].op, "%c%c%lf%lf", &operations[0].a.name[0], &operations[0].b.name[0], &operations[0].a.value, &operations[0].b.value) != 4) {
            printf("Invalid input. Please enter a valid operation.\n");
            continue;
        }

        // Perform operation
        for (k = 0; k < MAX_NUMBER_OF_VARIABLES; k++) {
            if (strcmp(variables[k].name, operations[0].a.name) == 0) {
                variables[k].value = operations[0].a.value;
            } else if (strcmp(variables[k].name, operations[0].b.name) == 0) {
                variables[k].value = operations[0].b.value;
            }
        }
    }

    // Print results
    for (k = 0; k < MAX_NUMBER_OF_VARIABLES; k++) {
        printf("%s: %f\n", variables[k].name, variables[k].value);
    }

    return 0;
}