//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a decimal number to hexadecimal
void decimalToHexadecimal(int decimal, char *hexadecimal) {
    int remainder;
    int index = 0;
    
    // Base case for decimal zero
    if (decimal == 0) {
        strcpy(hexadecimal, "0");
        return;
    }

    // Convert decimal to hexadecimal
    while (decimal != 0) {
        remainder = decimal % 16;

        // For values between 10 to 15, convert to 'A' to 'F'
        if (remainder < 10) {
            hexadecimal[index++] = remainder + '0';
        } else {
            hexadecimal[index++] = (remainder - 10) + 'A';
        }

        decimal /= 16; // Divide the decimal by 16
    }

    // Reverse the string to get the correct order
    hexadecimal[index] = '\0';
    strrev(hexadecimal); // Reverse the string
}

// Function to ensure the output is displayed correctly
void strrev(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to display the menu
void displayMenu() {
    printf("\nDecimal to Hexadecimal Converter\n");
    printf("================================\n");
    printf("1. Convert a Decimal Number\n");
    printf("2. Exit\n");
    printf("================================\n");
    printf("Select an option: ");
}

// Function to convert and display the hexadecimal result
void convertAndDisplayHex(int decimal) {
    char hexadecimal[20]; // Buffer to hold the hexadecimal value
    decimalToHexadecimal(decimal, hexadecimal);
    printf("Decimal: %d => Hexadecimal: %s\n", decimal, hexadecimal);
}

int main() {
    int choice;
    int decimalNum;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a decimal number: ");
                scanf("%d", &decimalNum);

                // Ensure user enters a non-negative integer
                if (decimalNum < 0) {
                    printf("Please enter a non-negative integer.\n");
                } else {
                    convertAndDisplayHex(decimalNum);
                }
                break;

            case 2:
                printf("Exiting the program. Goodbye!\n");
                exit(0); // Exit the program gracefully
            
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    }

    return 0;
}