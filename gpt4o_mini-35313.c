//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printBinary(int n) {
    int binary[32];
    int index = 0;

    // Build binary representation in reverse order
    if (n == 0) {
        printf("0");
        return;
    }

    while (n > 0) {
        binary[index++] = n % 2;
        n = n / 2;
    }

    // Print in correct order
    for (int i = index - 1; i >= 0; i--) {
        printf("%d", binary[i]);
    }
}

void convertDecimalToBinary(char *input) {
    // Attempt to convert the input string to an integer
    int decimal = atoi(input);
    printf("Decimal: %d\nBinary: ", decimal);
    printBinary(decimal);
    printf("\n");
}

void handleInput() {
    char input[256];

    while (1) {
        printf("Enter a decimal number (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        // Remove newline character
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        convertDecimalToBinary(input);
    }
}

int main() {
    printf("Welcome to the Decimal to Binary Converter!\n");
    printf("This program will convert decimal numbers to binary representation.\n");
    handleInput();
    return 0;
}