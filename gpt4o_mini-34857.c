//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BITS 32 // Maximum bits for an integer representation

void intToBinary(int n, char* binaryStr) {
    for (int i = MAX_BITS - 1; i >= 0; i--) {
        binaryStr[i] = (n & 1) ? '1' : '0';
        n >>= 1;
    }
    binaryStr[MAX_BITS] = '\0'; // Null-terminate the string
}

void printBinaryRepresentation(int n) {
    char binaryStr[MAX_BITS + 1];
    intToBinary(n, binaryStr);
    printf("Binary representation of %d is: %s\n", n, binaryStr);
}

void getInputAndConvert() {
    char input[20];
    int num;

    printf("Enter an integer number (or type 'exit' to quit): ");
    
    while (1) {
        fgets(input, sizeof(input), stdin);
        // Remove trailing newline
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Convert input to integer
        num = atoi(input);
        
        // Print the binary representation
        printBinaryRepresentation(num);
        printf("Enter another integer number (or type 'exit' to quit): ");
    }
}

void displayInstructions() {
    printf("====================================\n");
    printf("Welcome to the Retro C Binary Converter\n");
    printf("====================================\n");
    printf("Instructions:\n");
    printf("1. Enter an integer to see its binary equivalent.\n");
    printf("2. Type 'exit' to quit the program.\n");
    printf("====================================\n");
}

int main() {
    displayInstructions();
    getInputAndConvert();
    return 0;
}