//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function to convert binary number to decimal
int binaryToDecimal(char* binary) {
    int decimal = 0, power = 0;
    int length = strlen(binary);

    for (int i = length - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }

    return decimal;
}

// Function to convert decimal number to binary
void decimalToBinary(int decimal, char* binary) {
    int power = 0;

    while (decimal > 0) {
        binary[power++] = (decimal % 2) + '0';
        decimal /= 2;
    }

    binary[power] = '\0';
    reverse(binary, power - 1);
}

// Function to reverse a string
void reverse(char* str, int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to check if a string is a binary number
int isBinary(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        if (str[i]!= '0' && str[i]!= '1') {
            return 0;
        }
    }

    return 1;
}

int main() {
    char binary[MAX_SIZE], decimal[MAX_SIZE];

    printf("Enter a binary number: ");
    scanf("%s", binary);

    if (!isBinary(binary)) {
        printf("Invalid binary number\n");
        return 1;
    }

    int decimalNum = binaryToDecimal(binary);
    sprintf(decimal, "%d", decimalNum);

    printf("The decimal equivalent of %s is %s\n", binary, decimal);

    return 0;
}