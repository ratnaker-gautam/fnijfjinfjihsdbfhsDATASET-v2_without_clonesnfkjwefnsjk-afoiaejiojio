//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void decimalToBinary(int n) {
    if (n == 0) {
        printf("Binary: 0\n");
        return;
    }

    char binary[32];
    int index = 0;

    while (n > 0) {
        binary[index++] = (n % 2) + '0';
        n /= 2;
    }
    
    printf("Binary: ");
    for (int i = index - 1; i >= 0; i--) {
        putchar(binary[i]);
    }
    putchar('\n');
}

int main() {
    char input[MAX_INPUT];
    int decimalNumber;
    char continueConversion;

    printf("Welcome to the Decimal to Binary Converter!\n");

    do {
        printf("Please enter a decimal number (or 'exit' to quit): ");
        fgets(input, MAX_INPUT, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        decimalNumber = atoi(input);

        if (decimalNumber < 0) {
            printf("Please enter a non-negative integer!\n");
        } else {
            printf("Decimal: %d\n", decimalNumber);
            decimalToBinary(decimalNumber);
        }

        printf("Would you like to convert another number? (y/n): ");
        continueConversion = getchar();
        getchar(); // Consume the newline character left by getchar
    } while (continueConversion == 'y' || continueConversion == 'Y');

    printf("Thank you for using the Decimal to Binary Converter! Goodbye!\n");
    return 0;
}