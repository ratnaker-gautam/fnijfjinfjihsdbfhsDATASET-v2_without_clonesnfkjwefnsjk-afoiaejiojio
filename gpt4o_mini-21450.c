//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BITS 32

// Function to convert decimal to binary
void decimalToBinary(int num, char *binaryStr) {
    int i;
    for(i = 0; i < MAX_BITS; i++) {
        binaryStr[MAX_BITS - i - 1] = (num & (1 << i)) ? '1' : '0';
    }
    binaryStr[MAX_BITS] = '\0';
}

// Function to display binary in groups of four
void displayBinaryWithSpaces(const char *binaryStr) {
    for(int i = 0; i < MAX_BITS; i++) {
        if (i > 0 && i % 4 == 0) {
            printf(" "); // Add a space every four bits for readability
        }
        printf("%c", binaryStr[i]);
    }
    printf("\n");
}

// Function to read input until a valid decimal is provided
int getValidDecimalInput() {
    int num;
    char buffer[100];
    while (1) {
        printf("Enter a decimal number (0 to exit): ");
        fgets(buffer, sizeof(buffer), stdin);
        num = atoi(buffer);

        if (num >= 0 || num == 0) {
            return num; // Valid input
        } else {
            printf("Invalid input. Please enter a non-negative integer.\n");
        }
    }
}

// Main function for the shape-shifting Binary Converter
int main() {
    int decimalNumber;
    char binaryRepresentation[MAX_BITS + 1];
    
    printf("Welcome to the Shape-Shifting Binary Converter!\n");
    printf("This program will transform decimal numbers into their binary counterparts.\n");

    while(1) {
        decimalNumber = getValidDecimalInput();
        if (decimalNumber == 0) {
            printf("Exiting the program. Thank you!\n");
            break; // Exit the loop
        }

        decimalToBinary(decimalNumber, binaryRepresentation);
        printf("Decimal: %d\nBinary: ", decimalNumber);
        displayBinaryWithSpaces(binaryRepresentation);
    }

    return 0;
}