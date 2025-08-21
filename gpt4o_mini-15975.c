//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: excited
#include <stdio.h>   // To use printf and scanf
#include <stdlib.h>  // For dynamic memory allocation and exit function
#include <string.h>  // To manipulate strings

// Function to convert a decimal number to hexadecimal
void decimalToHexadecimal(int decimalValue) {
    if (decimalValue < 0) {
        printf("Negative numbers cannot be represented in hexadecimal!\n");
        return;   // Stop if the number is negative
    }

    // Buffer for hexadecimal representation
    char hexValue[20]; 
    int index = 0;

    // Handle the conversion
    do {
        int remainder = decimalValue % 16;
        // Convert to hexadecimal character
        if (remainder < 10) {
            hexValue[index++] = remainder + '0'; // Get digit ('0' to '9')
        } else {
            hexValue[index++] = (remainder - 10) + 'A'; // Get letter ('A' to 'F')
        }
        decimalValue /= 16; // Move to the next left digit
    } while (decimalValue > 0);

    // The string need to be reversed since we process from least significant to most
    hexValue[index] = '\0'; // Null-terminate the string
    strrev(hexValue); // Reverse the string to get the correct order

    // Excitedly print the result
    printf("✨ The hexadecimal representation is: %s ✨\n", hexValue);
}

// Function to reverse a string in-place
void strrev(char *str) {
    int n = strlen(str); // Calculate the length of the string
    for (int i = 0; i < n / 2; i++) {
        // Swap characters
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Main function to run our demo
int main() {
    // Variables for user input
    char input[20];
    int decimalValue;

    printf("🚀 Welcome to the Decimal to Hexadecimal Converter! 🚀\n");

    while (1) { // Continuous loop for repeated conversions
        printf("🎉 Please enter a decimal number (or type 'exit' to quit): ");
        scanf("%s", input); // Read user input as a string

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("🎈 Thanks for using the converter! Goodbye! 🎈\n");
            break; // Exit the loop if user types 'exit'
        }

        // Convert string input to integer
        decimalValue = atoi(input); // Convert the string to an integer
        
        // Call the conversion function
        decimalToHexadecimal(decimalValue);
    }
    
    return 0; // Return success code
}