//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function declarations
void binaryToHexadecimal(const char *binaryInput);
void printHexadecimal(char hexOutput[]);

// Main function
int main() {
    char binaryInput[65]; // Buffer to hold the binary input (up to 64 bits + null terminator)

    printf("Welcome to the Binary to Hexadecimal Converter!\n");
    printf("Please enter a binary number (max 64 bits): ");
    scanf("%64s", binaryInput); // Read user input, limiting to 64 bits

    // Check for valid binary input
    for(int i = 0; binaryInput[i] != '\0'; i++) {
        if (binaryInput[i] != '0' && binaryInput[i] != '1') {
            printf("Invalid binary input! Please ensure you only enter '0' or '1'.\n");
            return -1;
        }
    }

    // Convert binary to hexadecimal
    binaryToHexadecimal(binaryInput);

    return 0;
}

// Function to convert binary to hexadecimal
void binaryToHexadecimal(const char *binaryInput) {
    int len = strlen(binaryInput);
    int hexLength = (len + 3) / 4; // Calculate needed length for hexadecimal representation
    char *hexOutput = (char *)malloc(hexLength + 1); // Allocate memory for hexadecimal output
    if (hexOutput == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    hexOutput[hexLength] = '\0'; // Null terminate the hexadecimal string

    int index = hexLength - 1; // Start filling in hexadecimal output from the end
    for (int i = len - 1; i >= 0; i -= 4) {
        int decimalValue = 0;
        for (int j = 0; j < 4 && (i - j) >= 0; j++) {
            decimalValue += (binaryInput[i - j] - '0') * (1 << j); // Convert binary to decimal
        }
        if (decimalValue < 10) {
            hexOutput[index--] = decimalValue + '0'; // Convert to character for decimal values
        } else {
            hexOutput[index--] = (decimalValue - 10) + 'A'; // Convert to character for hex values A-F
        }
    }

    // If any leading zeros exist in the hexadecimal representation
    for (int k = 0; k < hexLength; k++) {
        if (hexOutput[k] != '0') {
            printHexadecimal(hexOutput + k);
            break;
        }
    }

    // If the entire output is zeros (for case input like "00000")
    if (index == hexLength - 1) {
        printf("Hexadecimal Representation: 0\n");
    }

    free(hexOutput); // Deallocate memory
}

// Function to print the hexadecimal output
void printHexadecimal(char hexOutput[]) {
    printf("Hexadecimal Representation: %s\n", hexOutput);
}