//Code Llama-13B DATASET v1.0 Category: Math exercise ; Style: detailed
/*
 * Program: Math Exercise
 * Description: A program that generates and solves a basic math exercise.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number within a range
int rand_range(int low, int high) {
    return low + rand() % (high - low + 1);
}

// Function to generate a basic math exercise
void generate_exercise(int a, int b, char op) {
    int result;

    switch (op) {
        case '+':
            result = a + b;
            break;
        case '-':
            result = a - b;
            break;
        case '*':
            result = a * b;
            break;
        case '/':
            result = a / b;
            break;
        default:
            break;
    }

    printf("The answer is: %d\n", result);
}

int main() {
    int a, b;
    char op;

    // Generate random numbers and operator
    a = rand_range(1, 10);
    b = rand_range(1, 10);
    op = "+-*/"[rand() % 4];

    // Generate the exercise
    generate_exercise(a, b, op);

    return 0;
}