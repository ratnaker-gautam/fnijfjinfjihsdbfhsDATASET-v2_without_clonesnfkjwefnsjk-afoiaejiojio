//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert an integer to its binary representation
void intToBinary(int num, char *binaryStr) {
    // Fill the binaryStr with 0's and 1's for the corresponding binary representation
    for (int i = 31; i >= 0; i--) {
        // Using the bitwise AND operator to determine if the bit is 1 or 0
        binaryStr[i] = (num & 1) ? '1' : '0';
        num >>= 1;
    }
    // Null-terminate the string
    binaryStr[32] = '\0';
}

// Function to convert a binary string to its integer representation
int binaryToInt(const char *binaryStr) {
    int num = 0;
    for (int i = 0; i < 32; i++) {
        // Every character is checked; if it is '1', its value is added
        if (binaryStr[i] == '1') {
            num |= (1 << (31 - i));
        }
    }
    return num;
}

// Function to display the binary representation of a number
void displayBinary(int num) {
    char binaryStr[33]; // 32 bits + 1 for the null terminator
    intToBinary(num, binaryStr);
    printf("The binary representation of %d is: %s\n", num, binaryStr);
}

// Function to prompt for user input and perform conversion
void promptForConversion() {
    char input[10];
    printf("Enter an integer (or type 'exit' to quit): ");
    
    while (fgets(input, sizeof(input), stdin)) {
        // Remove newline if present
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the converter. Goodbye!\n");
            break;
        }

        // Convert string to integer
        char *endptr;
        int num = strtol(input, &endptr, 10);
        
        // Validate conversion
        if (*endptr == '\0') { // Successful conversion
            displayBinary(num);
        } else {
            printf("Invalid input. Please enter an integer.\n");
        }

        printf("Enter an integer (or type 'exit' to quit): ");
    }
}

int main() {
    printf("Welcome to the Binary Converter!\n");
    promptForConversion();
    return 0;
}