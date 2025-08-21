//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void printHex(int number);
int isPositiveInteger(char *str);
int stringToInt(char *str);
void convertInputToHex(char *input);
void displayMenu();

int main() {
    char input[100];

    do {
        displayMenu();
        printf("Enter a positive integer (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);

        // Trim newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        convertInputToHex(input);

    } while (1);

    printf("Goodbye!\n");
    return 0;
}

// Function to display a menu
void displayMenu() {
    printf("\n=== Hexadecimal Converter ===\n");
    printf("1. Convert a positive integer to hexadecimal\n");
    printf("2. Type 'exit' to quit\n");
}

// Function to convert and print the input integer as hexadecimal
void convertInputToHex(char *input) {
    if (isPositiveInteger(input)) {
        int number = stringToInt(input);
        printf("The hexadecimal representation of %d is: ", number);
        printHex(number);
        printf("\n");
    } else {
        printf("Invalid input. Please enter a positive integer.\n");
    }
}

// Function to check if the string is a positive integer
int isPositiveInteger(char *str) {
    if (*str == '\0' || *str == '-') return 0;  // check for empty or negative
    while (*str) {
        if (*str < '0' || *str > '9') return 0;
        str++;
    }
    return 1; // valid positive integer
}

// Function to convert a string to an integer
int stringToInt(char *str) {
    int number = 0;
    while (*str) {
        number = number * 10 + (*str - '0');
        str++;
    }
    return number;
}

// Function to print the hexadecimal representation of a number
void printHex(int number) {
    if (number < 0) {
        number = -number; // handle negative numbers
    }
    if (number == 0) {
        printf("0");
        return;
    }

    char hexDigits[] = "0123456789ABCDEF";
    char hexString[20]; // Buffer to hold the hexadecimal string
    int index = 0;

    while (number > 0) {
        int remainder = number % 16; // Get remainder
        hexString[index++] = hexDigits[remainder]; // Map to hex character
        number /= 16; // Reduce number
    }

    // Print in reverse order
    printf("0x");
    for (index--; index >= 0; index--) {
        putchar(hexString[index]);
    }
}

// Additional functions could be added for further functionalities as needed