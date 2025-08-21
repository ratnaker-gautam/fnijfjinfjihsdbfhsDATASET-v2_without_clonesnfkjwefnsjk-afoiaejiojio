//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_OPERATIONS 100

typedef struct {
    int num;
    char operation;
} number_operation;

int main() {
    srand(time(NULL));

    // Initialize an array of number_operation structs
    number_operation numbers[MAX_NUMBERS];

    // Populate the array with random numbers and operations
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i].num = rand() % 100;
        numbers[i].operation = (char) rand() % 4;
    }

    // Perform the operations and print the results
    int result = 0;
    for (int i = 0; i < MAX_NUMBERS; i++) {
        switch (numbers[i].operation) {
            case '+':
                result += numbers[i].num;
                break;
            case '-':
                result -= numbers[i].num;
                break;
            case '*':
                result *= numbers[i].num;
                break;
            case '/':
                if (numbers[i].num == 0) {
                    printf("Error: Division by zero\n");
                    return 1;
                }
                result /= numbers[i].num;
                break;
        }
        printf("Operation %d: %d %c %d = %d\n", i+1, numbers[i].num, numbers[i].operation, result, result);
    }

    return 0;
}