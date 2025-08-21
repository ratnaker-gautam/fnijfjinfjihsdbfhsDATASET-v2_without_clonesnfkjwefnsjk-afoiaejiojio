//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void convertToHex(int decimal, char *hex) {
    char temp[20];
    int i = 0;
    while (decimal > 0) {
        int remainder = decimal % 16;

        // Convert remainder to hex character
        if (remainder < 10)
            temp[i++] = remainder + '0'; // '0' to '9'
        else
            temp[i++] = (remainder - 10) + 'A'; // 'A' to 'F'

        decimal /= 16;
    }
    temp[i] = '\0';

    // Reverse the string
    for (int j = 0; j < i; j++) {
        hex[j] = temp[i - 1 - j];
    }
    hex[i] = '\0'; // Null-terminate the string
}

int main() {
    int decimalNumber = 0;
    char hexNumber[20];
    char input[20];
    
    while (1) {
        printf("Enter a decimal number to convert to hexadecimal (or type 'exit' to quit): ");

        // Use fgets for safer input handling
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character if it exists
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Check if input is a valid number
        char *endPtr;
        decimalNumber = strtol(input, &endPtr, 10);
        
        if (*endPtr != '\0') {
            printf("Invalid input. Please enter a valid decimal number.\n");
            continue;
        }

        // Call the conversion function
        convertToHex(decimalNumber, hexNumber);

        // Output the results
        printf("Decimal: %d -> Hexadecimal: %s\n", decimalNumber, hexNumber);
        printf("---- Conversion complete! ----\n");
    }

    return 0;
}