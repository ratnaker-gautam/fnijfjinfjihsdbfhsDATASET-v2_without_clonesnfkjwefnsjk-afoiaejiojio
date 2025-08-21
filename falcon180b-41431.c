//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUMBER_LENGTH 1000
#define MAX_BINARY_LENGTH (MAX_NUMBER_LENGTH * 8 + 1)

// Function to convert decimal to binary
void decimalToBinary(int decimal, char* binary) {
    int i = 0;
    int remainder;
    while (decimal > 0) {
        remainder = decimal % 2;
        binary[i] = remainder + '0';
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse(binary, i);
}

// Function to convert binary to decimal
int binaryToDecimal(char* binary) {
    int decimal = 0;
    int length = strlen(binary);
    int i = 0;
    while (i < length) {
        if (binary[i] == '1') {
            decimal += pow(2, length - 1 - i);
        }
        i++;
    }
    return decimal;
}

// Function to reverse a string
void reverse(char* str, int length) {
    int i = 0;
    int j = length - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char decimal[MAX_NUMBER_LENGTH];
    char binary[MAX_BINARY_LENGTH];
    printf("Enter a decimal number: ");
    scanf("%s", decimal);
    decimalToBinary(atoi(decimal), binary);
    printf("Binary representation: %s\n", binary);
    printf("Decimal representation: %d\n", binaryToDecimal(binary));
    return 0;
}