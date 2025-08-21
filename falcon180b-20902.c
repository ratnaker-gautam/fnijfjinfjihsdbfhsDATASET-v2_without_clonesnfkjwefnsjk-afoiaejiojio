//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 1000000 // maximum size of the input binary number

// Function to convert a binary number to decimal
long long int binaryToDecimal(char* binary) {
    int size = strlen(binary);
    long long int decimal = 0;

    // loop through each character in the binary number
    for (int i = 0; i < size; i++) {
        // if the character is '1', add 2^i to the decimal value
        if (binary[i] == '1') {
            decimal += pow(2, size - i - 1);
        }
    }

    return decimal;
}

// Recursive function to convert a binary number to decimal
long long int binaryToDecimalRecursive(char* binary, int index) {
    int size = strlen(binary);

    // base case: if the index is out of bounds, return 0
    if (index >= size) {
        return 0;
    }

    // recursive case: call the function with the next index and add the current digit to the result
    return binary[index] - '0' + 2 * binaryToDecimalRecursive(binary, index + 1);
}

int main() {
    char binary[MAX_SIZE];

    // prompt the user to enter a binary number
    printf("Enter a binary number: ");
    fgets(binary, MAX_SIZE, stdin);

    // remove the newline character from the input
    binary[strcspn(binary, "\n")] = '\0';

    // convert the binary number to decimal and print the result
    long long int decimal = binaryToDecimal(binary);
    printf("Decimal value: %lld\n", decimal);

    // convert the binary number to decimal using recursion and print the result
    decimal = binaryToDecimalRecursive(binary, 0);
    printf("Recursive decimal value: %lld\n", decimal);

    return 0;
}