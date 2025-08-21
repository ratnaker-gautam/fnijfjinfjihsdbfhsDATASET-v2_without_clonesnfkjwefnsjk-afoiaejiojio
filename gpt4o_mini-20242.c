//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void convertToHex(int decimal);
void printHex(int decimal, char *buffer);

int main() {
    char input[50];
    int decimal;

    printf("⚡️ Oh my goodness! Welcome to the Decimal to Hexadecimal Converter! ⚡️\n");
    printf("🤯 Please enter a decimal number to convert (or type 'exit' to quit): \n");

    while (1) {
        printf("⬇️ Your input: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0; 

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("👋 Thank you for using the converter! Goodbye! 👋\n");
            break;
        }

        // Attempt to convert user input to integer
        char *endptr;
        decimal = strtol(input, &endptr, 10);
        
        // Validate conversion
        if (endptr == input || *endptr != '\0') {
            printf("😱 Oops! It seems like that's not a valid number. Please try again!\n");
            continue; // Prompt for a new input
        }

        // Calls the function to convert and print hexadecimal value
        convertToHex(decimal);
    }

    return 0;
}

void convertToHex(int decimal) {
    // Display the conversion result
    char buffer[20]; // Buffer to hold hex string
    printHex(decimal, buffer);
    printf("🧮 The decimal number: %d is converted to hexadecimal: %s\n", decimal, buffer);
}

void printHex(int decimal, char *buffer) {
    // 🥳 Convert decimal to hexadecimal representation!
    sprintf(buffer, "%X", decimal); // Use uppercase hex letters
}