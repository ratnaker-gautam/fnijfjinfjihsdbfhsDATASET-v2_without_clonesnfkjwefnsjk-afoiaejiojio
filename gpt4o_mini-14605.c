//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

// Function prototypes
void convertToHex(int num, char *hex);
void displayHexadecimalRepresentation(const char *hexRep, int originalNum);
int isValidNumber(const char *numStr);
void inputLoop();

int main() {
    inputLoop();
    return 0;
}

void inputLoop() {
    char input[MAX_INPUT];
    int number;
    
    while (1) {
        printf("Enter a decimal number to convert to hexadecimal (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;
        
        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Validate input
        if (!isValidNumber(input)) {
            printf("Invalid input. Please enter a valid decimal number.\n");
            continue;
        }

        // Convert string to integer
        number = atoi(input);
        
        // Array to store hexadecimal representation
        char hexRepresentation[20] = {0};
        convertToHex(number, hexRepresentation);
        displayHexadecimalRepresentation(hexRepresentation, number);
    }
}

void convertToHex(int num, char *hex) {
    int i = 0;
    int remainder;

    // Handle zero case
    if (num == 0) {
        strcpy(hex, "0");
        return;
    }

    // Convert number to hexadecimal
    while (num != 0) {
        remainder = num % 16;
        
        if (remainder < 10) {
            hex[i] = remainder + '0'; // Convert to ASCII character
        } else {
            hex[i] = (remainder - 10) + 'A'; // Convert to ASCII character (A-F)
        }
        
        num /= 16;
        i++;
    }
    
    hex[i] = '\0'; // Null-terminate the string
    
    // Reverse the string
    for (int j = 0; j < i / 2; j++) {
        char temp = hex[j];
        hex[j] = hex[i - 1 - j];
        hex[i - 1 - j] = temp;
    }
}

void displayHexadecimalRepresentation(const char *hexRep, int originalNum) {
    printf("Decimal: %d => Hexadecimal: %s\n", originalNum, hexRep);
}

int isValidNumber(const char *numStr) {
    // Simple validation for negative numbers and empty strings
    if (numStr == NULL || numStr[0] == '\0' || (numStr[0] == '-' && strlen(numStr) == 1)) {
        return 0; // Invalid
    }
    
    // Check if all characters are digits
    for (int i = 0; numStr[i] != '\0'; i++) {
        if (numStr[i] < '0' || numStr[i] > '9') {
            return 0; // Invalid
        }
    }
    
    return 1; // Valid number
}