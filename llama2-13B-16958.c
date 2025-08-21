//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define some constants and variables
const int MAGIC_NUMBER = 42; // because why not? 😄
int num1, num2, sum, difference, product, quotient, remainder;

// Function to print a cheerful message
void print_message(const char* message) {
    printf("🎉 %s 🎉\n", message);
}

// Function to get two numbers from the user
void get_numbers() {
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
}

// Function to calculate the sum, difference, product, and quotient
void calculate() {
    sum = num1 + num2;
    difference = num1 - num2;
    product = num1 * num2;
    quotient = num1 / num2;
    remainder = num1 % num2;
}

int main() {
    // Print a cheerful message to start
    print_message("Welcome to the math party! 🎉");

    // Get two numbers from the user
    get_numbers();

    // Calculate the sum, difference, product, and quotient
    calculate();

    // Print the results
    printf("Sum: %d\n", sum);
    printf("Difference: %d\n", difference);
    printf("Product: %d\n", product);
    printf("Quotient: %d\n", quotient);
    printf("Remainder: %d\n", remainder);

    // Print another cheerful message to end
    print_message("Thanks for playing the math game! 🎉");

    return 0;
}