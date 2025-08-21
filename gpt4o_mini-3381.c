//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1024

// Function Prototypes
void toHex(int num, char *hexStr);
int isValidInput(char *str);
void clearBuffer(void);
void printMenu(void);

int main() {
    char input[MAX_SIZE];
    int number;
    char hexStr[MAX_SIZE];

    // Operating in a loop for continuous conversion
    while (1) {
        printMenu();
        printf("Enter a decimal number (or 'exit' to quit): ");
        fgets(input, MAX_SIZE, stdin);
        
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;  

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Hexadecimal Converter. Farewell!\n");
            break;
        }

        // Validate input
        if (!isValidInput(input)) {
            printf("Invalid input! Please enter a valid decimal number.\n");
            continue;
        }

        // Convert string to integer
        number = atoi(input);

        // Convert decimal to hexadecimal
        toHex(number, hexStr);
        printf("The hexadecimal equivalent of %d is: %s\n", number, hexStr);
    }
    
    return 0;
}

// Function to convert decimal to hexadecimal
void toHex(int num, char *hexStr) {
    int i = 0;

    // Handling zero specifically
    if (num == 0) {
        strcpy(hexStr, "0");
        return;
    }

    while (num != 0) {
        int remainder = num % 16;
        if (remainder < 10) {
            hexStr[i++] = remainder + '0';
        } else {
            hexStr[i++] = (remainder - 10) + 'A'; // For upper case hexadecimal letters
        }
        num = num / 16;
    }
    hexStr[i] = '\0';

    // Reverse the string
    for (int j = 0; j < i / 2; j++) {
        char temp = hexStr[j];
        hexStr[j] = hexStr[i - j - 1];
        hexStr[i - j - 1] = temp;
    }
}

// Function to validate input
int isValidInput(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) {
            return 0; // Invalid input if a non-digit is found
        }
    }
    return 1; // Valid input
}

// Function to print menu
void printMenu() {
    printf("\n---------- Hexadecimal Converter ----------\n");
    printf("1. Convert Decimal to Hexadecimal\n");
    printf("Type 'exit' to close the program.\n");
    printf("-------------------------------------------\n");
}

// Function to clear buffer (if needed)
void clearBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}