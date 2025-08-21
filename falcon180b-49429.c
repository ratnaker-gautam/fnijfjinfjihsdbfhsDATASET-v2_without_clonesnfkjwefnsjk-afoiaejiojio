//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100

// Function to convert binary to decimal
int binaryToDecimal(char *binary) {
    int decimal = 0, base = 1;
    int length = strlen(binary);
    for (int i = length - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += base;
        }
        base *= 2;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char *binary) {
    int i = 0;
    while (decimal > 0) {
        binary[i] = (decimal % 2) + '0';
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse(binary);
}

// Function to reverse a string
void reverse(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char binary[MAX_INPUT_LENGTH];
    char decimal[MAX_INPUT_LENGTH];
    int choice;
    int decimalValue;

    do {
        printf("Please enter the binary number to be converted to decimal: ");
        scanf("%s", binary);

        decimalValue = binaryToDecimal(binary);
        sprintf(decimal, "%d", decimalValue);

        printf("The decimal equivalent of %s is %s.\n\n", binary, decimal);

        printf("Please choose the conversion you want to perform:\n");
        printf("1. Convert a binary number to decimal.\n");
        printf("2. Convert a decimal number to binary.\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Please enter the binary number to be converted to decimal: ");
                scanf("%s", binary);
                decimalValue = binaryToDecimal(binary);
                sprintf(decimal, "%d", decimalValue);
                printf("The decimal equivalent of %s is %s.\n\n", binary, decimal);
                break;
            case 2:
                printf("Please enter the decimal number to be converted to binary: ");
                scanf("%d", &decimalValue);
                decimalToBinary(decimalValue, binary);
                printf("The binary equivalent of %d is %s.\n\n", decimalValue, binary);
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}