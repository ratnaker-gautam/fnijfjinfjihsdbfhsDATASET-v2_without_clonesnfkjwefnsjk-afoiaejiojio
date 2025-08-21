//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Declare a function to convert binary to decimal
int binToDec(int bin);

// Declare a function to convert decimal to binary
int decToBin(int dec);

int main() {
    // Ask the user for a binary number to convert
    printf("Enter a binary number: ");
    int bin = 0;
    scanf("%o", &bin);

    // Convert the binary number to decimal
    int dec = binToDec(bin);

    // Print the decimal number
    printf("Decimal: %d\n", dec);

    // Ask the user for a decimal number to convert
    printf("Enter a decimal number: ");
    dec = 0;
    scanf("%d", &dec);

    // Convert the decimal number to binary
    bin = decToBin(dec);

    // Print the binary number
    printf("Binary: %o\n", bin);

    return 0;
}

// Function to convert binary to decimal
int binToDec(int bin) {
    int dec = 0;
    while (bin > 0) {
        dec += (bin % 2) * pow(2, (int)log2(bin));
        bin /= 2;
    }
    return dec;
}

// Function to convert decimal to binary
int decToBin(int dec) {
    int bin = 0;
    while (dec > 0) {
        bin = (dec % 2) + (bin * 2);
        dec /= 2;
    }
    return bin;
}