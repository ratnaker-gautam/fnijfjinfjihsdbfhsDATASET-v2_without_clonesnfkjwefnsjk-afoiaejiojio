//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void printHeader() {
    printf("**********************************\n");
    printf("**  DECIMAL TO HEXADECIMAL APP  **\n");
    printf("**********************************\n");
}

void printFooter() {
    printf("**********************************\n");
    printf("**  Thank you for using!        **\n");
    printf("**********************************\n");
}

void convertToHex(int decimal) {
    char hex[20];
    int temp = decimal;
    int index = 0;

    if (decimal == 0) {
        strcpy(hex, "0");
    } else {
        while (temp > 0) {
            int remainder = temp % 16;

            if (remainder < 10) {
                hex[index++] = remainder + '0';
            } else {
                hex[index++] = (remainder - 10) + 'A';
            }

            temp /= 16;
        }
        hex[index] = '\0';
        
        // Reverse the string
        for (int i = 0; i < index / 2; i++) {
            char tempChar = hex[i];
            hex[i] = hex[index - i - 1];
            hex[index - i - 1] = tempChar;
        }
    }

    printf("Decimal: %d  ->  Hexadecimal: %s\n", decimal, hex);
}

int isValidDecimal(char* input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Invalid input
        }
    }
    return 1; // Valid input
}

int main() {
    char input[MAX_INPUT];
    int decimal;

    printHeader();
    
    while (1) {
        printf("Enter a decimal number (or type 'exit' to quit): ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (!isValidDecimal(input)) {
            printf("Invalid input. Please enter a valid decimal number.\n");
            continue;
        }

        decimal = atoi(input);
        convertToHex(decimal);
    }

    printFooter();
    return 0;
}