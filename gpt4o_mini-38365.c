//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

// Function to convert an integer to a hexadecimal string
void intToHex(int number, char *hexString) {
    int index = 0;

    if (number == 0) {
        strcpy(hexString, "0");
        return;
    }

    while (number > 0) {
        int remainder = number % 16;

        if (remainder < 10) {
            hexString[index++] = '0' + remainder;
        } else {
            hexString[index++] = 'A' + (remainder - 10);
        }

        number /= 16;
    }

    // Reverse the string to get the correct order
    hexString[index] = '\0';
    int start = 0;
    int end = index - 1;

    while (start < end) {
        char temp = hexString[start];
        hexString[start] = hexString[end];
        hexString[end] = temp;
        start++;
        end--;
    }
}

// Function to display the conversion result
void displayConversion(int number, char *hexString) {
    printf("Decimal: %d | Hexadecimal: %s\n", number, hexString);
}

// Main function to run the converter
int main() {
    char input[BUFFER_SIZE];
    char hexString[BUFFER_SIZE];
    int number;

    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("\nEnter a decimal number: ");
        fgets(input, BUFFER_SIZE, stdin);

        // Check for exit command
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Convert input to integer
        number = atoi(input);

        // Check if the input is a valid number
        if (number == 0 && input[0] != '0' && input[0] != '\n') {
            printf("Invalid input! Please enter a valid decimal number.\n");
            continue;
        }

        // Convert to hexadecimal
        intToHex(number, hexString);
        displayConversion(number, hexString);
    }

    return 0;
}