//Falcon2-11B DATASET v1.0 Category: Binary Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Convert a binary number to decimal
int binaryToDecimal(char *binary) {
    int decimal = 0;
    int power = 1;
    for (int i = strlen(binary) - 1; i >= 0; i--) {
        int digit = binary[i] - '0';
        decimal += digit * power;
        power *= 2;
    }
    return decimal;
}

// Convert a decimal number to binary
char *decimalToBinary(int decimal) {
    int len = 0;
    char *binary = (char *)malloc(sizeof(char) * (decimal + 1));
    binary[len++] = '0';
    while (decimal > 0) {
        int digit = decimal % 2;
        decimal /= 2;
        binary[len++] = '0' + digit;
    }
    reverse(binary, len);
    return binary;
}

// Reverse a string
void reverse(char *str, int len) {
    int i, j;
    for (i = 0, j = len - 1; i < j; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char binary[100];
    int decimal;

    printf("Enter a binary number: ");
    fgets(binary, sizeof(binary), stdin);
    binary[strcspn(binary, "\n")] = '\0'; // Remove the trailing newline character

    decimal = binaryToDecimal(binary);
    printf("Decimal: %d\n", decimal);

    char *binary_decimal = decimalToBinary(decimal);
    printf("Binary: %s\n", binary_decimal);

    free(binary_decimal);
    return 0;
}