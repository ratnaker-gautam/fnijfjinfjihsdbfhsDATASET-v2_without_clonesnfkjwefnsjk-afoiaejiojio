//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

// Function to convert decimal to binary
void convertToBinary(int num) {
    // Allocate an array to hold binary digits
    int binary[32];  // Supporting 32-bit integers
    int index = 0;

    // Handle the case when number is zero
    if (num == 0) {
        printf("Binary: 0\n");
        return;
    }

    // Perform the conversion from decimal to binary
    while (num > 0) {
        binary[index] = num % 2; // Store the remainder
        num = num / 2;            // Divide by 2
        index++;
    }

    // Print the binary representation in reverse order
    printf("Binary: ");
    for (int i = index - 1; i >= 0; i--) {
        printf("%d", binary[i]);
    }
    printf("\n");
}

// Function to read input integer and provide conversion options
void readAndConvert() {
    int number;

    printf("Enter a decimal number (or type 'exit' to quit): ");
    
    // Loop until the user types 'exit'
    while (1) {
        // Check if the input is a number or 'exit'
        char input[20];
        fgets(input, sizeof(input), stdin);

        // Remove the newline character if exists
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Convert input to integer
        number = atoi(input);
        
        // Call the conversion function
        convertToBinary(number);
        printf("Enter another decimal number (or type 'exit' to quit): ");
    }
}

int main() {
    printf("Welcome to the Decimal to Binary Converter!\n");
    printf("You can convert decimal numbers into binary format.\n");
    readAndConvert();

    return 0;
}