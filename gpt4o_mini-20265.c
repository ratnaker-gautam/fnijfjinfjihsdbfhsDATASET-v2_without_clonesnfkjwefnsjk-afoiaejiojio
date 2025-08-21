//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

void convertToHex(int decimalNumber) {
    char hexDigits[] = "0123456789ABCDEF";
    char hexResult[20];  // Buffer to hold the hex representation
    int index = 0;

    if (decimalNumber == 0) {
        printf("Hexadecimal: 0\n");
        return;
    }

    // Process the decimal number to generate hexadecimal
    while (decimalNumber > 0) {
        int remainder = decimalNumber % 16;
        hexResult[index++] = hexDigits[remainder];
        decimalNumber /= 16;
    }

    // Hex digits are generated in reverse order, so let's print them
    printf("Hexadecimal: ");
    for (int i = index - 1; i >= 0; i--) {
        putchar(hexResult[i]);
    }
    printf("\n");
}

int main() {
    char input[100];
    int decimalNumber;

    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("Please enter a decimal number (positive integer only): ");

    while (1) {
        // Read input from the user
        fgets(input, sizeof(input), stdin);
        
        // Try to convert the input to an integer
        char *endPtr;
        decimalNumber = strtol(input, &endPtr, 10);
        
        // Validate the input
        if (endPtr == input || *endPtr != '\0' && *endPtr != '\n') {
            printf("Invalid input. Please enter a positive integer:\n");
            continue;
        }
        if (decimalNumber < 0) {
            printf("Negative numbers are not allowed. Please enter a positive integer:\n");
            continue;
        }

        // If input is valid, break the loop
        break;
    }

    // Call function to convert decimal to hexadecimal
    convertToHex(decimalNumber);
    
    // Ending the Program
    printf("Thank you for using the Decimal to Hexadecimal Converter. Goodbye!\n");
    return 0;
}