//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    int num1, num2, sum, product, quotient, remainder;
    char operation;

    printf("Welcome to the Arithmetic Wonderland!\n");

    // Initialize variables
    num1 = 12;
    num2 = 25;
    operation = '+';

    // Generate a random operation
    switch (getrandom() % 4) {
        case 0:
            operation = '+';
            break;
        case 1:
            operation = '-';
            break;
        case 2:
            operation = '*';
            break;
        case 3:
            operation = '/';
            break;
    }

    // Perform the operation
    if (operation == '+') {
        sum = num1 + num2;
    } else if (operation == '-') {
        sum = num1 - num2;
    } else if (operation == '*') {
        product = num1 * num2;
    } else if (operation == '/') {
        quotient = num1 / num2;
        remainder = num1 % num2;
    }

    // Print the result
    printf("The result of %d %c %d is %d\n", num1, operation, num2, sum);

    // Generate a random number to play again
    srand(time(NULL));
    num1 = rand() % 100;
    num2 = rand() % 100;

    // Ask the user if they want to play again
    printf("Do you want to play again? (y/n): ");
    char response = getchar();

    // Loop if the user wants to play again
    while (response == 'y' || response == 'Y') {
        // Call the program again
        main();
    }

    return 0;
}