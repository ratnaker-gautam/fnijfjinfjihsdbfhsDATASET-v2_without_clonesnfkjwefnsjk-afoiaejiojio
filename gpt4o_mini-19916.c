//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Function to convert decimal to binary
void decimalToBinary(int decimal) {
    if (decimal == 0) {
        printf("Binary: 0\n");
        return;
    }
    
    int binary[32]; // Array to hold binary digits
    int index = 0; // Counter for binary array

    // Convert decimal to binary
    while (decimal > 0) {
        binary[index] = decimal % 2;
        decimal /= 2;
        index++;
    }

    printf("Binary: ");
    
    // Print binary in reverse order
    for (int i = index - 1; i >= 0; i--) {
        printf("%d", binary[i]);
    }
    printf("\n");
}

// Function to check if an input is a valid decimal number
int isValidDecimal(char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Invalid character found
        }
    }
    return 1; // All characters are valid
}

// Main function with user interaction
int main() {
    char input[100];
    
    printf("Welcome to the Decimal to Binary Converter!\n");
    printf("=================================================\n");
    
    while (1) {
        printf("Please enter a positive decimal number (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Decimal to Binary Converter! Goodbye!\n");
            break; // Exit the loop
        }

        // Validate the input
        if (!isValidDecimal(input)) {
            printf("Oops! That doesn't seem to be a valid positive decimal number. Try again!\n");
            continue; // Continue to the next iteration
        }

        // Convert valid input from string to integer
        int decimalNumber = atoi(input);

        // Ensure the number is non-negative
        if (decimalNumber < 0) {
            printf("Whoa! Negative numbers are not allowed. Please enter a positive number.\n");
            continue;
        }

        // Call the conversion function
        decimalToBinary(decimalNumber);
    }

    return 0; // Program ends successfully
}