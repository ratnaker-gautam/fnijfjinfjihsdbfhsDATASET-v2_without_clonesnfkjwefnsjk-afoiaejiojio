//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 100
#define MAX_STR_LEN 50

// Declare a struct to hold the binary and decimal representations
typedef struct {
    char binary[MAX_NUMBER];
    int decimal;
} binary_t;

// Declare a function to convert binary to decimal
binary_t binary_to_decimal(char binary[MAX_NUMBER]) {
    binary_t result;
    int i, j;

    // Initialize result with all zeroes
    memset(result.binary, 0, MAX_NUMBER);
    result.decimal = 0;

    // Loop through each bit in the binary string
    for (i = 0; i < strlen(binary); i++) {
        // If the bit is 1, add the corresponding power of 2 to the result
        if (binary[i] == '1') {
            for (j = 0; j < 8; j++) {
                result.decimal += (1 << j) * pow(2, j);
            }
        }
    }

    return result;
}

// Declare a function to convert decimal to binary
char* decimal_to_binary(int decimal) {
    char* binary = malloc(MAX_NUMBER * sizeof(char));
    int i = 0;

    // Loop through each digit in the decimal number
    while (decimal != 0) {
        // If the digit is not zero, add the corresponding bit to the binary string
        if (decimal & 1) {
            binary[i] = '1';
        } else {
            binary[i] = '0';
        }
        decimal >>= 1;
        i++;
    }

    return binary;
}

int main() {
    // Declare a binary string and convert it to decimal
    char binary[] = "10101010";
    binary_t binary_decimal = binary_to_decimal(binary);
    printf("Decimal: %d\n", binary_decimal.decimal);

    // Declare a decimal number and convert it to binary
    int decimal = 25;
    char* binary_str = decimal_to_binary(decimal);
    printf("Binary: %s\n", binary_str);

    // Free memory
    free(binary_str);

    return 0;
}