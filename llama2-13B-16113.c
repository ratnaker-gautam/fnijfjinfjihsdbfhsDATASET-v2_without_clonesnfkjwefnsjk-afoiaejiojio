//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE 1024

// Function to convert binary to decimal
int binaryToDecimal(char binary[MAX_INPUT_SIZE]) {
    int decimal = 0;
    for (int i = 0; i < MAX_INPUT_SIZE; i++) {
        if (binary[i] == '1') {
            decimal += pow(2, i);
        }
    }
    return decimal;
}

// Function to convert decimal to binary
int decimalToBinary(int decimal) {
    char binary[MAX_OUTPUT_SIZE];
    int i = 0;
    while (decimal != 0) {
        binary[i] = (decimal % 2 == 0) ? '0' : '1';
        decimal /= 2;
        i++;
    }
    return binary[0];
}

int main() {
    char binaryInput[MAX_INPUT_SIZE];
    int decimalInput;
    char binaryOutput[MAX_OUTPUT_SIZE];

    // Get the input binary string from the user
    printf("Enter a binary string (max %d characters): ", MAX_INPUT_SIZE);
    fgets(binaryInput, MAX_INPUT_SIZE, stdin);

    // Convert the input binary string to decimal
    decimalInput = binaryToDecimal(binaryInput);

    // Print the decimal input
    printf("Decimal input: %d\n", decimalInput);

    // Convert the decimal input to binary
    binaryOutput[0] = decimalToBinary(decimalInput);

    // Print the binary output
    printf("Binary output: %s\n", binaryOutput);

    return 0;
}