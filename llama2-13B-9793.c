//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NUMBER_OF_BITS 32
#define MAX_NUMBER_OF_DECIMAL_DIGITS 100

// Function to convert binary to decimal
int binaryToDecimal(int binaryNumber) {
    int decimal = 0;
    int i = 0;

    while (binaryNumber != 0) {
        decimal = decimal * 2 + (binaryNumber % 2);
        binaryNumber /= 2;
        i++;
    }

    return decimal;
}

// Function to print the binary representation of a number
void printBinary(int number) {
    int i = 0;

    while (number != 0) {
        printf("%d", number % 2);
        number /= 2;
        i++;
    }

    printf("\n");
}

// Function to print the decimal representation of a number
void printDecimal(int number) {
    int i = 0;

    while (number != 0) {
        printf("%d", number);
        number /= 10;
        i++;
    }

    printf("\n");
}

int main() {
    srand(time(NULL));

    int binaryNumber = (rand() % 2) ? 1 : 0;
    int decimalNumber = binaryToDecimal(binaryNumber);

    printf("The binary representation of %d is: ", decimalNumber);
    printBinary(binaryNumber);

    printf("\nThe decimal representation of %d is: ", decimalNumber);
    printDecimal(decimalNumber);

    return 0;
}