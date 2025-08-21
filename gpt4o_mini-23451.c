//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

void printBanner() {
    printf("===========================================\n");
    printf("      Welcome to Decimal to Hexadecimal Converter\n");
    printf("===========================================\n");
    printf("Instructions: Enter a decimal integer to convert it to hexadecimal.\n");
    printf("Type 'exit' to terminate the session.\n");
}

char* decimalToHex(int decimal) {
    static char hex[9]; // Enough space for 8 hex digits and '\0'
    sprintf(hex, "%X", decimal);
    return hex;
}

void convertDecimalToHex() {
    char input[20];
    int decimal;

    while (1) {
        printf("Enter a decimal number (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the converter. Goodbye!\n");
            break;
        }

        // Convert string input to number
        decimal = atoi(input);

        // If conversion failed (if input was not a valid number)
        if (decimal == 0 && input[0] != '0') {
            printf("Invalid input! Please enter a valid decimal integer.\n");
            continue;
        }

        char* hex = decimalToHex(decimal);
        printf("Decimal: %d => Hexadecimal: %s\n", decimal, hex);
    }
}

int main() {
    printBanner();
    convertDecimalToHex();
    return 0;
}