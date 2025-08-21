//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 100

// Function to convert binary to decimal
int binaryToDecimal(char* binaryStr) {
    int decimal = 0;
    int len = strlen(binaryStr);
    for (int i = 0; i < len; i++) {
        if (binaryStr[i] == '1') {
            decimal += pow(2, len - i - 1);
        }
    }
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char* binaryStr) {
    int len = 0;
    while (decimal > 0) {
        binaryStr[len++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binaryStr[len] = '\0';
    reverse(binaryStr, len);
}

// Function to reverse a string
void reverse(char* str, int len) {
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int main() {
    char binaryStr[MAX_LINE_LEN];
    char decimalStr[MAX_LINE_LEN];
    printf("Enter a binary number: ");
    scanf("%s", binaryStr);

    // Convert binary to decimal
    int decimal = binaryToDecimal(binaryStr);

    // Convert decimal to binary
    sprintf(decimalStr, "%d", decimal);
    decimalToBinary(decimal, decimalStr);

    printf("Decimal equivalent of %s is %s\n", binaryStr, decimalStr);

    return 0;
}