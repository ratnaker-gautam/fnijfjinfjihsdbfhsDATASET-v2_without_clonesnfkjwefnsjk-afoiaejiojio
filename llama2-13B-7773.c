//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    int random_number;
    double math_ops[5];
    char operation;

    srand(time(NULL));

    // Generate a random number between 1 and 10
    random_number = rand() % 10 + 1;

    // Generate a random math operation (add, subtract, multiply, divide)
    operation = '+';
    if (random() % 2) {
        operation = '-';
    } else if (random() % 3) {
        operation = '*';
    } else {
        operation = '/';
    }

    // Generate a random math value (positive or negative)
    double value = (double)random_number * (random() % 2 ? -1 : 1);

    // Perform the math operation
    math_ops[0] = value;
    switch (operation) {
        case '+':
            math_ops[1] = value + random_number;
            break;
        case '-':
            math_ops[1] = value - random_number;
            break;
        case '*':
            math_ops[1] = value * random_number;
            break;
        case '/':
            math_ops[1] = value / random_number;
            break;
        default:
            math_ops[1] = 0;
            break;
    }

    // Print the result
    printf("The result of %c %c is %f\n", operation, random_number, math_ops[1]);

    return 0;
}