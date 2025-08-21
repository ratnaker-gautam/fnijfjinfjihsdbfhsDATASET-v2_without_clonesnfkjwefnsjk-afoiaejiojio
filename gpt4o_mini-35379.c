//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

// Function to convert decimal to binary recursively
void decimalToBinaryRec(int n) {
    if (n > 1) {
        decimalToBinaryRec(n / 2);
    }
    printf("%d", n % 2);
}

// Function to convert decimal to binary using an iterative method
void decimalToBinaryIter(int n) {
    int binary[32]; 
    int index = 0;

    while (n > 0) {
        binary[index++] = n % 2; 
        n = n / 2;
    }

    for (int i = index - 1; i >= 0; i--) {
        printf("%d", binary[i]);
    }
}

// Function to validate user input
int validateInput(char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Invalid character found
        }
    }
    return 1; // Valid input
}

// Main function
int main() {
    char input[100];
    int number;

    printf("Welcome to the Decimal to Binary Converter!\n");
    printf("Please enter a positive decimal number (or 'exit' to quit): ");

    while (1) {
        // Get input from the user
        fgets(input, sizeof(input), stdin);
        
        // Check if user wants to exit
        if (input[0] == 'e' && input[1] == 'x' && input[2] == 'i' && input[3] == 't') {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Validate the input
        if (!validateInput(input)) {
            printf("Invalid input. Please enter a positive decimal number.\n");
            continue;
        }

        // Convert string to an integer
        number = atoi(input);
        if (number < 0) {
            printf("Please enter a positive decimal number.\n");
            continue;
        }

        // Display binary representation using recursion
        printf("Binary representation (recursive): ");
        decimalToBinaryRec(number);
        printf("\n");

        // Display binary representation using iteration
        printf("Binary representation (iterative): ");
        decimalToBinaryIter(number);
        printf("\n");

        // Ask for another input
        printf("Please enter another positive decimal number (or 'exit' to quit): ");
    }

    return 0;
}