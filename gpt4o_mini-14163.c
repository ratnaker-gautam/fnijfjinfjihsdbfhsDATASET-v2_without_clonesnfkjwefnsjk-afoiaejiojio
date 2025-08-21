//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a decimal number to hexadecimal
void decimalToHexadecimal(int decimalNumber, char *hexadecimal) {
    int remainder;
    int index = 0;
    char temp;

    // Handle the case when the decimal number is zero
    if (decimalNumber == 0) {
        strcpy(hexadecimal, "0");
        return;
    }

    // Loop until the decimal number becomes zero
    while (decimalNumber != 0) {
        remainder = decimalNumber % 16;
        
        // Convert remainder to hexadecimal character
        if (remainder < 10)
            hexadecimal[index++] = remainder + '0';
        else
            hexadecimal[index++] = remainder - 10 + 'A';

        decimalNumber /= 16;
    }

    hexadecimal[index] = '\0'; // Null-terminate the string

    // Reverse the string to get the correct hexadecimal representation
    for (int i = 0; i < index / 2; i++) {
        temp = hexadecimal[i];
        hexadecimal[i] = hexadecimal[index - i - 1];
        hexadecimal[index - i - 1] = temp;
    }
}

// Function to convert a hexadecimal number to decimal
int hexadecimalToDecimal(const char *hexadecimal) {
    int decimalNumber = 0;
    int base = 1;
    int length = strlen(hexadecimal);

    // Loop through the hexadecimal string in reverse
    for (int i = length - 1; i >= 0; i--) {
        char currentChar = hexadecimal[i];

        // Convert character to decimal equivalent
        if (currentChar >= '0' && currentChar <= '9') {
            decimalNumber += (currentChar - '0') * base;
        } else if (currentChar >= 'A' && currentChar <= 'F') {
            decimalNumber += (currentChar - 'A' + 10) * base;
        }

        base *= 16; // Update base to the next power of 16
    }

    return decimalNumber;
}

// Main function to drive the program
int main() {
    int decimalValue;
    char hexadecimalValue[20];
    char input[20];
    int continueConversion;

    printf("Welcome to the Hexadecimal Converter!\n");
    printf("This program allows you to convert between decimal and hexadecimal values.\n");

    do {
        printf("\nChoose an option:\n");
        printf("1. Convert Decimal to Hexadecimal\n");
        printf("2. Convert Hexadecimal to Decimal\n");
        printf("3. Exit\n");
        printf("Enter your choice (1-3): ");
        fgets(input, sizeof(input), stdin);
        int choice = atoi(input);

        switch (choice) {
            case 1:
                printf("Enter a decimal number: ");
                fgets(input, sizeof(input), stdin);
                decimalValue = atoi(input);
                decimalToHexadecimal(decimalValue, hexadecimalValue);
                printf("Hexadecimal value: %s\n", hexadecimalValue);
                break;

            case 2:
                printf("Enter a hexadecimal number: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0; // Remove trailing newline.
                decimalValue = hexadecimalToDecimal(input);
                printf("Decimal value: %d\n", decimalValue);
                break;

            case 3:
                printf("Exiting the Hexadecimal Converter. Goodbye!\n");
                continueConversion = 0;
                break;

            default:
                printf("Invalid choice! Please choose 1, 2, or 3.\n");
                continueConversion = 1;
                break;
        }
    } while (continueConversion != 0);

    return 0;
}