//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OPERATIONS 10
#define MAX_NUMBERS 5

// Function to perform arithmetic operations
void perform_operations(int *numbers, int operations[MAX_OPERATIONS][MAX_NUMBERS]);

int main() {
    int numbers[MAX_NUMBERS] = {1, 2, 3, 4, 5};
    int operations[MAX_OPERATIONS][MAX_NUMBERS];

    // Initialize operations array
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        for (int j = 0; j < MAX_NUMBERS; j++) {
            operations[i][j] = 0;
        }
    }

    // Get operations from user
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        printf("Enter operation %d: ", i + 1);
        scanf("%d", &operations[i][0]);
        for (int j = 1; j < MAX_NUMBERS; j++) {
            printf("Enter number %d: ", j + 1);
            scanf("%d", &operations[i][j]);
        }
    }

    // Perform operations
    perform_operations(numbers, operations);

    // Print results
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    return 0;
}

// Function to perform arithmetic operations
void perform_operations(int *numbers, int operations[MAX_OPERATIONS][MAX_NUMBERS]) {
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        for (int j = 0; j < MAX_NUMBERS; j++) {
            switch (operations[i][j]) {
                case 1: // Addition
                    numbers[j] += operations[i][j + 1];
                    break;
                case 2: // Subtraction
                    numbers[j] -= operations[i][j + 1];
                    break;
                case 3: // Multiplication
                    numbers[j] *= operations[i][j + 1];
                    break;
                case 4: // Division
                    if (operations[i][j + 1] == 0) {
                        printf("Error: division by zero\n");
                        return;
                    }
                    numbers[j] /= operations[i][j + 1];
                    break;
                default:
                    printf("Invalid operation\n");
                    return;
            }
        }
    }
}