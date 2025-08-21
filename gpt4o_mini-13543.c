//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100

// Function to convert decimal to hexadecimal
void decimalToHexadecimal(int decimal, char *hexadecimal) {
    int remainder;
    int i = 0;

    // Handle zero input
    if (decimal == 0) {
        strcpy(hexadecimal, "0");
        return;
    }
    
    while (decimal != 0) {
        remainder = decimal % 16;

        // Convert remainder to correct character representation
        if (remainder < 10) {
            hexadecimal[i] = remainder + '0';
        } else {
            hexadecimal[i] = remainder - 10 + 'A';
        }
        
        decimal /= 16;
        i++;
    }
    
    // Reverse the string
    hexadecimal[i] = '\0';
    for (int j = 0; j < i / 2; j++) {
        char temp = hexadecimal[j];
        hexadecimal[j] = hexadecimal[i - j - 1];
        hexadecimal[i - j - 1] = temp;
    }
}

// Function to validate the input
int validateInput(char *input) {
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] < '0' || input[i] > '9') {
            printf("Invalid input: %s is not a number.\n", input);
            return 0;
        }
    }
    return 1;
}

int main() {
    char input[MAX_INPUT_SIZE];
    char hexadecimal[MAX_INPUT_SIZE];
    int decimal;

    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    while (1) {
        printf("Please enter a decimal number (or type 'exit' to quit): ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        
        // Trim newline character from input if it's present
        input[strcspn(input, "\n")] = '\0';

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the converter. Goodbye!\n");
            break;
        }

        // Validate the input
        if (!validateInput(input)) {
            continue;
        }

        // Convert input string to integer
        decimal = atoi(input);

        // Convert decimal to hexadecimal
        decimalToHexadecimal(decimal, hexadecimal);
        
        // Display the result
        printf("The hexadecimal representation of %d is: %s\n", decimal, hexadecimal);
    }

    return 0;
}