//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 20

// Function to convert decimal to hexadecimal
void decimalToHexadecimal(int decimal, char *hexadecimal) {
    int index = 0;
    while (decimal != 0) {
        int remainder = decimal % 16;
        if (remainder < 10) {
            hexadecimal[index++] = 48 + remainder; // 48 is ASCII for '0'
        } else {
            hexadecimal[index++] = 55 + remainder; // 55 is ASCII for 'A'
        }
        decimal = decimal / 16;
    }
    hexadecimal[index] = '\0'; // Null-terminate the string

    // Reverse the string
    for (int i = 0; i < index / 2; i++) {
        char temp = hexadecimal[i];
        hexadecimal[i] = hexadecimal[index - i - 1];
        hexadecimal[index - i - 1] = temp;
    }
}

// Function to get user input
void getUserInput() {
    char input[MAX_INPUT_SIZE];
    int decimalValue;

    printf("Welcome to the Hexadecimal Converter!\n");
    printf("Please enter a decimal number to convert (0 to exit): ");
    
    while (1) {
        fgets(input, MAX_INPUT_SIZE, stdin);
        decimalValue = atoi(input);
        
        if (decimalValue == 0 && input[0] != '0') {
            printf("Invalid input. Please enter a valid decimal number: ");
            continue; // Repeat the input prompt
        } else if (decimalValue < 0) {
            printf("Negative numbers are not allowed. Please enter a positive decimal number: ");
            continue; // Repeat the input prompt
        } else if (decimalValue == 0) {
            printf("Thank you for using the Hexadecimal Converter!\n");
            break; // Exit the loop
        }

        char hexadecimal[20];
        decimalToHexadecimal(decimalValue, hexadecimal);
        printf("The hexadecimal representation of %d is: %s\n", decimalValue, hexadecimal);
        
        // Prompt for another input
        printf("\nPlease enter another decimal number (0 to exit): ");
    }
}

int main() {
    getUserInput();
    return 0;
}