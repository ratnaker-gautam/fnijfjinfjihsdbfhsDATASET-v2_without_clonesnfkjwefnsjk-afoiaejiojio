//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_HEX_SIZE (MAX_INPUT_SIZE * 2)

void clearBuffer() {
    while (getchar() != '\n')
        ;
}

void toHex(int decimalNumber, char* hexString) {
    int index = 0;
    if (decimalNumber == 0) {
        hexString[index++] = '0';
        hexString[index] = '\0';
        return;
    }

    while (decimalNumber != 0) {
        int remainder = decimalNumber % 16;
        if (remainder < 10)
            hexString[index++] = remainder + '0';
        else
            hexString[index++] = remainder - 10 + 'A';
        decimalNumber /= 16;
    }
    hexString[index] = '\0';

    // Reverse the string
    for (int i = 0; i < index / 2; i++) {
        char temp = hexString[i];
        hexString[i] = hexString[index - 1 - i];
        hexString[index - 1 - i] = temp;
    }
}

int isValidInput(const char* input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isdigit(input[i])) {
            return 0;
        }
    }
    return 1;
}

void paranoidPrompt() {
    printf("Warning: You are entering into a critical area!\n");
    printf("Only enter valid non-negative integers.\n");
    printf("Failure to comply will lead to unexpected behavior!\n");
}

int main() {
    char input[MAX_INPUT_SIZE];
    char hexString[MAX_HEX_SIZE];
    int decimalNumber;

    paranoidPrompt();

    while (1) {
        printf("Enter a non-negative integer (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character if present
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break; // Exit condition
        }
        
        if (!isValidInput(input)) {
            printf("Alert: Invalid input detected! Please enter a valid non-negative integer!\n");
            continue;
        }

        decimalNumber = atoi(input);
        
        if (decimalNumber < 0) {
            printf("Warning: Negative integer detected! Please enter a non-negative integer!\n");
            continue;
        }

        toHex(decimalNumber, hexString);
        printf("The hexadecimal representation of %d is: %s\n", decimalNumber, hexString);

        // Paranoia check to confirm successful conversion
        if (decimalNumber != 0 && strcmp(hexString, "0") != 0) {
            printf("Conversion successful! Proceed with caution!\n");
        } else {
            printf("Unexpected behavior during conversion, please re-enter your input!\n");
        }

        clearBuffer(); // Clear any extra input
    }

    printf("Exiting the paranoid converter program. Stay safe!\n");
    return 0;
}