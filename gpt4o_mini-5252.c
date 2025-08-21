//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100

void convertToHex(int decimal, char *hexString) {
    int index = 0;
    unsigned int num = (unsigned int)decimal;

    // Ensure hexString is null-terminated
    hexString[0] = '\0';

    // Convert decimal to hexadecimal
    if (num == 0) {
        strcat(hexString, "0");
        return;
    }

    while (num > 0) {
        int remainder = num % 16;

        // Convert remainder to proper hex character
        if (remainder < 10) {
            hexString[index] = remainder + '0';
        } else {
            hexString[index] = (remainder - 10) + 'A';
        }

        index++;
        num /= 16;
    }
    hexString[index] = '\0';

    // Reverse the string to get the correct hexadecimal representation
    for (int i = 0; i < index / 2; i++) {
        char temp = hexString[i];
        hexString[i] = hexString[index - i - 1];
        hexString[index - i - 1] = temp;
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char hexString[MAX_INPUT_LENGTH / 2]; // Enough space for hexadecimal digits
    int decimalNumber;

    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("Enter a decimal number to convert (or type 'exit' to quit): ");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);

        // Check for exit command
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the converter. Thank you for using it!\n");
            break;
        }

        // Convert the input string to an integer
        decimalNumber = atoi(input);

        // Validate the conversion
        if (decimalNumber == 0 && strcmp(input, "0\n") != 0 && strcmp(input, "0") != 0) {
            printf("Invalid input! Please enter a valid decimal number.\n");
            continue;
        }

        // Convert the decimal number to hexadecimal
        convertToHex(decimalNumber, hexString);
        
        // Output the result
        printf("Decimal: %d | Hexadecimal: %s\n", decimalNumber, hexString);
    }

    return 0;
}