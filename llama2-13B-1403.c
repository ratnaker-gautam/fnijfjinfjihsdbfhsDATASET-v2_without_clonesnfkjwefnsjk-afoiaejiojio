//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_INPUT_LEN 1024
#define MAX_NUMBER_LEN 32

// Define a struct to represent a binary number
typedef struct {
    char digits[MAX_INPUT_LEN];
    int len;
} binary_t;

// Define a function to convert a decimal number to binary
binary_t decimal_to_binary(int decimal) {
    binary_t bin;
    int i = 0;

    // Loop until the decimal number is 0
    while (decimal != 0) {
        // Divide the decimal number by 2
        decimal /= 2;

        // If the result is 0, add a 1 to the binary string
        if (decimal == 0) {
            bin.digits[i++] = '1';
        }

        // If the result is not 0, add a 0 to the binary string
        else {
            bin.digits[i++] = '0';
        }
    }

    // Set the length of the binary string
    bin.len = i;

    return bin;
}

// Define a function to convert a binary number to decimal
int binary_to_decimal(binary_t bin) {
    int decimal = 0;
    int i = 0;

    // Loop until the end of the binary string
    while (i < bin.len) {
        // If the current digit is 1, add the corresponding power of 2 to the decimal number
        if (bin.digits[i] == '1') {
            decimal += (1 << (bin.len - i - 1));
        }

        // Increment the index and repeat the loop
        i++;
    }

    return decimal;
}

// Define a function to print the binary and decimal representations of a number
void print_binary_decimal(int decimal) {
    binary_t bin = decimal_to_binary(decimal);
    printf("Binary: %s\n", bin.digits);
    printf("Decimal: %d\n", binary_to_decimal(bin));
}

int main() {
    // Test the decimal_to_binary function
    print_binary_decimal(123);

    // Test the binary_to_decimal function
    print_binary_decimal(binary_to_decimal(decimal_to_binary(123)));

    // Test the print_binary_decimal function with a negative number
    print_binary_decimal(-456);

    // Test the print_binary_decimal function with a very large number
    print_binary_decimal(1234567890);

    return 0;
}