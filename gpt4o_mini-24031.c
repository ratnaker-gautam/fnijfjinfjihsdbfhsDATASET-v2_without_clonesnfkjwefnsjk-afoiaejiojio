//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void decimalToBinary(int decimal, char *binary);
int binaryToDecimal(const char *binary);
void displayMenu();
char* getUserInput();
void processInput(const char *input);

// Main function
int main() {
    displayMenu();

    while (1) {
        char *input = getUserInput();
        
        if (strcmp(input, "exit") == 0) {
            free(input);
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        processInput(input);
        free(input);
    }

    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("\n*** Decimal and Binary Converter ***\n");
    printf("Enter 'exit' to quit the program.\n");
    printf("Input can be a decimal number or a binary number.\n");
    printf("Please enter a number: ");
}

// Function to read user input
char* getUserInput() {
    char *input = malloc(64);
    
    if (input == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    fgets(input, 64, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove trailing newline character
    return input;
}

// Function to process user input
void processInput(const char *input) {
    // Check if the input is a binary number
    if (input[0] == '0' && input[1] == 'b') {
        // Binary input, convert to decimal
        int decimal = binaryToDecimal(input + 2); // Skip the "0b" prefix
        printf("Binary: %s, Decimal: %d\n", input, decimal);
    } else {
        // Decimal input, convert to binary
        int decimal = atoi(input);
        char binary[65]; // 64 bits + 1 for '\0'
        decimalToBinary(decimal, binary);
        printf("Decimal: %s, Binary: %s\n", input, binary);
    }
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char *binary) {
    if (decimal == 0) {
        strcpy(binary, "0");
        return;
    }

    binary[0] = '\0'; // Initialize the binary string
    int index = 0;

    while (decimal > 0) {
        binary[index++] = (decimal % 2) + '0'; // Get the least significant bit
        decimal /= 2; // Divide by 2 for the next bit
    }

    // Reverse the string since we get the binary digits in reverse order
    binary[index] = '\0'; // Null-terminate the string
    for (int i = 0; i < index / 2; i++) {
        char temp = binary[i];
        binary[i] = binary[index - 1 - i];
        binary[index - 1 - i] = temp;
    }
}

// Function to convert binary to decimal
int binaryToDecimal(const char *binary) {
    int decimal = 0;
    int base = 1; // 2^0

    for (int i = strlen(binary) - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += base; // Add 2^i if the bit is 1
        }
        base *= 2; // Move to the next bit
    }

    return decimal;
}