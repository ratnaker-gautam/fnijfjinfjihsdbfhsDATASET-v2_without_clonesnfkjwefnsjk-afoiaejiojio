//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert binary to decimal
int binaryToDecimal(char* binary) {
    int decimal = 0;
    int power = 0;
    int length = strlen(binary);

    // Iterate over each character in the binary string
    for (int i = length - 1; i >= 0; i--) {
        // If the current character is a 1, add 2^power to the decimal value
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        // Increment the power for the next iteration
        power++;
    }

    return decimal;
}

// Function to convert decimal to binary
char* decimalToBinary(int decimal) {
    int power = 0;
    char* binary = (char*) malloc(sizeof(char) * 9);

    // Initialize the binary string with leading zeros
    strcpy(binary, "000000000");

    // Iterate over each power of 2 until we reach the decimal value
    while (decimal > 0) {
        // If the current power of 2 is less than or equal to the decimal value,
        // add a 1 to the binary string and subtract the power of 2 from the decimal value
        if (decimal >= pow(2, power)) {
            strcat(binary, "1");
            decimal -= pow(2, power);
        }
        // Increment the power for the next iteration
        power++;
    }

    // Remove any leading zeros from the binary string
    int length = strlen(binary);
    while (binary[length - 1] == '0') {
        length--;
    }
    binary[length] = '\0';

    return binary;
}

int main() {
    char* binary = "101010";
    int decimal = binaryToDecimal(binary);
    char* newBinary = decimalToBinary(decimal);

    printf("Binary: %s\n", binary);
    printf("Decimal: %d\n", decimal);
    printf("New Binary: %s\n", newBinary);

    free(newBinary);
    return 0;
}